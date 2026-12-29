"""Local pilot roster, creation drafts and the menu preview. CPython 2.5."""
import math
import sys

# Limits of the original roster layer and Account.NAME_LENGTH.
CAP = 5
NAME_LENGTH = 15
_NAME = 'ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 -_\'.'
_CHOICES = {'class': 6, 'hair': 3, 'gender': 2, 'clothes': 3}
_COLOURS = ('eyeColour', 'skinColour', 'hairColour1', 'hairColour2', 'clothesColour1', 'clothesColour2')
_ORDER = ('class', 'species', 'gender', 'hair', 'clothes') + _COLOURS
_OUTFIT = ('clothes', 'clothesColour1', 'clothesColour2')
# What the original creation layer starts from.
_DEFAULT = dict([(key, 128) for key in _COLOURS])
_DEFAULT.update({'class': 0, 'species': 0, 'gender': 1, 'hair': 0, 'clothes': 0})


class Refused(Exception):
    """A request the player can correct; its text is shown as written."""


class Draft(object):
    """Unsaved appearance. It lapses with the menu scene it was opened in."""
    def __init__(self, menu, source, values, equipped):
        self.menu = menu
        # Name of the pilot being customized, or None while creating one.
        self.source = source
        self.values = values
        self.equipped = equipped


_draft = None
_facing = 0


def _current():
    import compat
    if _draft is not None and _draft.menu is compat.state.menu:
        return _draft
    return None


def _mode():
    """The original selection mode, once its first pilot is on display."""
    import compat
    state = compat.state
    if state.player is not None or state.queued or not state.menu or not state.menu.selected:
        return None
    mode = compat.BW.storage().mode
    if isinstance(mode, compat.BW.CharSelection.CharSelection):
        return mode
    return None


def _equipped(pilot):
    return pilot.get('offline', {}).get('inventory_equipped', ())


def _values(pilot):
    return dict([(key, pilot[key]) for key in _ORDER])


def _dress(values, equipped):
    """An equipped shirt covers the base outfit without replacing it."""
    import wardrobe
    return wardrobe.overlay(dict(values), equipped)


def appearance():
    import compat
    state = compat.state
    player = state.player
    if player is not None:
        # The live model already wears the equipped shirt. Race avatars carry
        # no class, and briefly no model while they enter their space.
        source = getattr(player, 'cm', player)
        look = _dress(_DEFAULT, getattr(player, 'equipped', ()))
        for key in ('gender', 'hair', 'clothes') + _COLOURS:
            look[key] = getattr(source, key, look[key])
        look['class'] = getattr(player, 'class', 0)
        return look
    draft = _current()
    if draft is not None:
        return _dress(draft.values, draft.equipped)
    pilot = state.pilot
    if state.menu and state.menu.selected:
        pilot = state.menu.selected
    return _dress(_values(pilot), _equipped(pilot))


def preview():
    """Menu avatar as (yaw, clip, phase)."""
    import actors
    clip, phase = actors.preview(appearance()['gender'])
    return math.pi+math.radians(_facing), clip, phase


def _ascii(name):
    return str(''.join([' ' <= c <= '~' and c or '?' for c in name]))


def query(parts):
    mode = _mode()
    if mode is None:
        return []
    draft = _current()
    kind = ''
    if draft is not None:
        kind = draft.source is None and 'new' or 'edit'
    if parts == ['archived']:
        try:
            active = [p['name'] for p in mode.layer.chardata]
            return [[_ascii(name)] for name, _ in _archived(active)]
        except (ValueError, RuntimeError, IOError):
            return []
    rows = [['status', kind, str(mode.layer.selected), str(CAP), str(_facing)]]
    if draft is not None:
        rows.append(_row('draft', draft.source or '', 0, _dress(draft.values, draft.equipped)))
    for pilot in mode.layer.chardata:
        rows.append(_row('pilot', pilot['name'], pilot.get('offline', {}).get('gold', 0),
                         _dress(_values(pilot), _equipped(pilot))))
    return rows


def _row(kind, name, gold, look):
    return [kind, _ascii(name), str(gold), str(look['item'])]+[str(int(look[key])) for key in _ORDER]


def _integer(text, count):
    if not text.isdigit() or len(text) > 3 or int(text) >= count:
        raise Refused('That setting is not available.')
    return int(text)


def _select(mode, args):
    global _draft
    index = _integer(args[0], len(mode.layer.chardata))
    _draft = None
    mode.layer.click_char(index)


def _new(mode, args):
    global _draft
    if len(mode.layer.chardata) >= CAP:
        raise Refused('The roster is full (%d pilots).' % CAP)
    _draft = Draft(mode.layer.scene, None, dict(_DEFAULT), ())


def _edit(mode, args):
    global _draft
    pilot = mode.layer.scene.selected
    _draft = Draft(mode.layer.scene, pilot['name'], _values(pilot), _equipped(pilot))


def _set(mode, args):
    draft = _current()
    if draft is None or not args or len(args) % 2:
        raise Refused('There is no pilot to change.')
    changes = {}
    for i in range(0, len(args), 2):
        key = args[i]
        if key in _COLOURS:
            count = 256
        else:
            count = _CHOICES.get(key, 0)
        if draft.source is not None and (key == 'class' or draft.equipped and key in _OUTFIT):
            raise Refused('That setting is fixed for this pilot.')
        changes[key] = _integer(args[i+1], count)
    draft.values.update(changes)


def _turn(mode, args):
    global _facing
    _facing = _integer(args[0], 360)


def _roster():
    import profile
    stream = profile.open('player.dat', 'r')
    try:
        lines = [line for line in stream.read().split('\n') if line.strip()]
    finally:
        stream.close()
    return lines, [profile.literal(line) for line in lines]


def _commit(mode, lines, index):
    """Replace the file as one validated unit, then let the menu reload it."""
    import profile
    stream = profile.open('player.dat', 'w')
    stream.write('\n'.join(lines)+'\n')
    stream.close()
    mode._load_and_apply(index)


def _archived(active):
    # Roster membership is decided solely by player.dat. A stale backup left
    # by an interrupted removal/restore can never become a second active pilot.
    import profile
    import skyhost
    raw = skyhost.read_save('hangar.dat')
    profile._scan(raw)
    entries = []
    for line in raw.splitlines():
        if line.strip():
            name = profile.literal(line)['name']
            if name not in active:
                entries.append((name, line))
    return entries


def _archive(mode, args):
    import skyhost
    lines, records = _roster()
    if len(lines) <= 1:
        raise Refused('Keep at least one pilot in the roster.')
    names = [p['name'] for p in records]
    index = mode.layer.selected
    if _current() is not None or index >= len(names) or names[index] != args[0]:
        raise Refused('Confirm the selected pilot name first.')
    stored = [line for _, line in _archived(names)]
    stored.append(lines.pop(index))
    skyhost.write_save('hangar.dat', '\n'.join(stored)+'\n')
    _commit(mode, lines, min(len(lines)-1, index))


def _restore(mode, args):
    lines, records = _roster()
    if _current() is not None or len(lines) >= CAP:
        raise Refused('Free a pilot slot before restoring.')
    for name, line in _archived([p['name'] for p in records]):
        if name == args[0]:
            lines.append(line)
            _commit(mode, lines, len(lines)-1)
            return
    raise Refused('That pilot is no longer archived.')


def _save(mode, args):
    global _draft
    draft = _current()
    if draft is None:
        raise Refused('There is no pilot to save.')
    lines, records = _roster()
    names = [record['name'] for record in records]
    if draft.source is None:
        name = args and args[0].strip() or ''
        if not name:
            raise Refused('You must give your character a name.')
        if len(name) > NAME_LENGTH:
            raise Refused('That name is too long.')
        if [c for c in name if c not in _NAME]:
            raise Refused('Use letters, numbers, spaces and - _ \' . only.')
        if name.lower() in [other.lower() for other in names]:
            raise Refused("You already have a character named '%s'." % name)
        if name.lower() in [saved.lower() for saved, _ in _archived(names)]:
            raise Refused('That pilot is archived. Restore it from the roster.')
        if len(records) >= CAP:
            raise Refused('The roster is full (%d pilots).' % CAP)
        import compat
        data = dict(draft.values, name=name)
        # The account server used to dress a new pilot in the chosen outfit.
        record = {'name': name, 'class': data['class'], 'data': data,
                  'offline': {'gold': 0, 'inventory_bag': [],
                              'inventory_equipped': compat.BW._build_starting_wardrobe(data)}}
        index = len(lines)
        lines.append(repr(record))
    else:
        if draft.source not in names:
            raise Refused('That pilot is no longer in the saved roster.')
        index = names.index(draft.source)
        record = records[index]
        data = record.setdefault('data', {})
        for key in ('gender', 'hair', 'clothes')+_COLOURS:
            data[key] = draft.values[key]
            # Top-level fields win over the nested ones when a pilot loads.
            if key in record:
                record[key] = draft.values[key]
        # Every other pilot's line is written back exactly as it was read.
        lines[index] = repr(record)
    _commit(mode, lines, index)
    _draft = None


_VERBS = {'select': (_select, 1), 'new': (_new, 0), 'edit': (_edit, 0), 'set': (_set, None),
          'turn': (_turn, 1), 'save': (_save, None), 'archive': (_archive, 1), 'restore': (_restore, 1)}


def command(parts):
    global _draft, _facing
    if parts == ['cancel']:
        _draft = None
        _facing = 0
        return ''
    action, count = _VERBS.get(parts and parts[0] or '', (None, None))
    if action is None or count is not None and len(parts) != count+1:
        return 'Unknown pilot request.'
    mode = _mode()
    if mode is None:
        return 'Pilots can only be changed on the character screen.'
    try:
        action(mode, parts[1:])
    except Refused:
        return str(sys.exc_info()[1])
    except (ValueError, IOError, RuntimeError):
        print('[pilots] %s failed: %s' % (parts[0], sys.exc_info()[1]))
        return 'The pilot could not be saved. Nothing was changed.'
    return ''
