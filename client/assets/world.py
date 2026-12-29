"""Place static scene models from the space's outdoor and indoor chunks."""

from array import array
import re
from pathlib import Path
from tempfile import NamedTemporaryFile

from .mesh import IDENTITY, compose


def _transform(node, source):
    # Packed sections store the four basis/position rows as a single vector.
    transforms = node.all('transform')
    if len(transforms) != 1:
        raise ValueError(f'{source}: expected one transform')
    fields = transforms[0].value.split(None, 12)
    if len(fields) != 12:
        raise ValueError(f'{source}: expected a 4x3 transform')
    try:
        matrix = tuple(map(float, fields))
    except ValueError as exc:
        raise ValueError(f'{source}: invalid transform component') from exc
    # The outdoor grid spans signed 16-bit coordinates in 100-metre cells.
    # Bound both factors before composing in order to keep float32 math finite.
    if not all(-10_000_000 <= value <= 10_000_000 for value in matrix):
        raise ValueError(f'{source}: nonfinite or out-of-range transform')
    return matrix


def _dyes(model, source):
    result = {}
    for dye in model.all('dye'):
        name = dye.get('name')
        tint = dye.get('tint')
        if not name or not tint or name in result:
            raise ValueError(f'{source}: incomplete or duplicate dye {name!r}')
        result[name] = tint
    return result


def build(store, builder, space: str) -> dict:
    """Append world placements, leaving terrain to terrain.build."""
    match = re.fullmatch(r'(?:spaces/)?([a-z0-9_-]+)', space, re.ASCII | re.IGNORECASE)
    if not match:
        raise ValueError(f'Invalid space name: {space!r}')
    prefix = 'spaces/' + match[1]
    outdoor = indoor = placements = dyed = 0
    resources = set()
    placed = []

    # Overlappers and portals describe visibility, not ownership. One indoor
    # shell can overlap multiple outdoor cells, or have only a portal link.
    for key in store.keys(prefix):
        filename = key.rsplit('/', 1)[-1].lower()
        if not filename.endswith('.chunk'):
            continue
        if filename.endswith('o.chunk'):
            outdoor += 1
        elif filename.endswith('i.chunk'):
            indoor += 1
        else:
            raise ValueError(f'{key}: unknown chunk type')
        if outdoor + indoor > 65_536:
            raise ValueError(f'{prefix}: too many chunks')

        chunk = store.section(key)
        parent = _transform(chunk, key)
        for number, model in enumerate(chunk.all('model'), 1):
            source = f'{key} model {number}'
            local = _transform(model, source)
            world = compose(local, parent)
            dyes = _dyes(model, source)
            parts = model.all('resource')
            if not parts:
                raise ValueError(f'{source}: missing model resource')
            for part in parts:
                resource = part.value.replace('\\', '/')
                if (not resource.lower().endswith(('.model', '.visual')) or
                        ':' in resource or '\0' in resource or
                        any(s in ('', '.', '..') for s in resource.split('/'))):
                    raise ValueError(f'{source}: invalid model resource {resource!r}')
                if placements >= 262_144:
                    raise ValueError(f'{prefix}: too many model placements')
                try:
                    if dyes:
                        builder.model(resource, world, dyes=dyes)
                        dyed += 1
                    else:
                        builder.model(resource, world)
                except (ValueError, FileNotFoundError) as exc:
                    exc.add_note(f'Placing {resource} from {source}')
                    raise
                placed.append((resource.lower(), tuple(sorted(dyes.items())), world))
                resources.add(resource.casefold())
                placements += 1

    if not outdoor + indoor:
        raise FileNotFoundError(f'{prefix}: no .chunk files')
    builder.placed = placed
    return dict(chunks=outdoor + indoor, outdoor_chunks=outdoor, indoor_chunks=indoor,
                models=placements, resources=len(resources), dyed_models=dyed)


def catalog(builder, space: str) -> str:
    """Describe which staged instances form each authored model, for the map kit.

    Models come first in the scene, in placement order; every remaining instance
    is one terrain tile. The scene itself keeps no trace of this grouping.
    """
    models, places = {}, []
    lines = []

    def number(values):
        return ' '.join(f'{v:.9g}' for v in array('f', values))

    def model(name, parts, ground=0):
        if name in models:
            raise ValueError(f'{space}: duplicate catalog model {name!r}')
        if not name.isascii() or not name.isprintable() or name != name.strip() or len(name) > 1024:
            raise ValueError(f'{space}: invalid catalog model name {name!r}')
        models[name] = len(models)
        lines.append(f'model {len(parts)} {ground} {name}')
        lines.extend(f'part {mesh} {number(matrix)}' for mesh, matrix in parts)

    first = 0
    for resource, dyes, world in builder.placed:
        name = '|'.join((resource, *(f'{matter}={tint}' for matter, tint in dyes)))
        parts = builder.cache[resource, dyes]
        if name not in models:
            model(name, parts)
        staged = builder.instances[first:first+len(parts)]
        if staged != [(mesh, compose(matrix, world)) for mesh, matrix in parts]:
            raise ValueError(f'{space}: scene instances do not match placement of {name}')
        places.append(f'place {models[name]} {number(world)}')
        first += len(parts)
    for mesh, world in builder.instances[first:]:
        name = f'terrain/{space}/{world[9]:g} {world[11]:g}'
        model(name, [(mesh, IDENTITY)], 1)
        places.append(f'place {models[name]} {number(world)}')
    return '\n'.join(('SKYCAT01', f'space {space}', f'scene {len(builder.meshes)} {len(builder.instances)}',
                      f'models {len(models)}', *lines, f'placements {len(places)}', *places, 'end', ''))


def write_catalog(builder, root, space: str) -> dict:
    data = catalog(builder, space).encode('ascii')
    if len(data) > 8 << 20:
        raise ValueError(f'{space}: map catalog too large')
    path = Path(root)/(space+'.catalog')
    # Stage beside the target: a private temp directory's ACL would survive the
    # rename and deny the AppContainer.
    stream = NamedTemporaryFile(dir=path.parent, delete=False)
    staged = Path(stream.name)
    try:
        with stream:
            stream.write(data)
        staged.replace(path)
    finally:
        staged.unlink(missing_ok=True)
    return dict(catalog=path.name, placements=data.count(b'\nplace '), bytes=len(data))
