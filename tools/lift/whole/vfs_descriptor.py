"""Emit the three reviewed bootstrap blobs from one local commit. No worktree or guest IO."""

import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys
import threading
from dataclasses import asdict, dataclass


REVISION = '913311e027f30ba27b887cb5a66569b8ffe7329d'
PREFIX = 'Storm Hawks Sky Race/dev/'
MAX_FILE = 8192
CHECKOUT_PATHS = 'ba189eafb9d604f445372e0e04bc05ed0ea5d35ef859a5c1308c7d67f060093c'


@dataclass(frozen=True)
class Pin:
    directory: str
    leaf: str
    oid: str
    size: int
    sha256: str


# Directory and leaf are literals owned by this producer, not derived from XML or guest names.
MODULE = Pin('game', 'paths.xml', '2d6b0913cff990e17d1f4a2e57c7208b7ae89916', 281,
             '5764255cafb26fb38955ce052340d7efb500a955f50d1cff72f75e8c6a369fd8')
RESOURCES = (
    Pin('res', 'resources.xml', '5755a805e27dc7a9cd15dd2a429e03b693e1a6c9', 467,
        '9a57506684c7a6ed7599998fc6a055239f443a41d1363d801a807036cc41265b'),
    Pin('big_res_packed', 'resources.xml', 'cba719a4e8e739d0742d885e10b67be1038d353e', 4970,
        'e4344ec619a0b939013ca1426b77203b495f9535a51893803b5f0fcd801e1038'),
)
PINS = (MODULE, *RESOURCES)


class Rejected(ValueError):
    """Only constant error descriptions: do not echo untrusted fields or Git diagnostics."""


def need(ok, reason):
    if not ok:
        raise Rejected(reason)


def source_name(pin):
    return PREFIX + pin.directory + '/' + pin.leaf


def check_listing(raw):
    expected = sorted((source_name(p), p.oid) for p in PINS)
    need(raw == b''.join(f'100644 blob {oid}\t{name}\0'.encode('ascii') for name, oid in expected),
         'pinned tree mode, type, identity, path or order differs')


def check_pin(pin, raw):
    need(0 < len(raw) == pin.size <= MAX_FILE, 'invalid blob size')
    need(hashlib.sha256(raw).hexdigest() == pin.sha256, 'unreviewed blob bytes')


# Positive grammar for the stock module descriptor. No XML parser, DTD, PI, entities,
# attributes, arbitrary comments or relative path resolution. The byte pin is separate.
_WS = rb'[ \t\r\n]*'
_COMMENTS = (b'<!-- Path defines the root location of any available resources. -->',
             b'<!-- Multiple entries allow for multiple resource locations. -->',
             b'<!-- Path precedence is in order of listing. -->')
_PATHS = re.compile(_WS.join((b'<root>', b'<Paths>',
    rb'(?:(?:' + b'|'.join(re.escape(c) for c in _COMMENTS) + rb')' + _WS + rb'){0,3}<Path>',
    rb'\.\./res', b'</Path>', b'<Path>', rb'\.\./big_res_packed', b'</Path>',
    b'</Paths>', b'</root>')) + _WS)


def check_paths(raw):
    need(0 < len(raw) <= MAX_FILE and _PATHS.fullmatch(raw), 'unapproved module paths form or order')


# Structural vocabulary of the two reviewed v0 packed sections. All suffixes below
# describe *inert reference strings*. Neither the producer nor the C++ catalog opens them.
_LEAVES = {group: frozenset(names.split()) for group, names in {
    '': '',
    'system': ('textureDetailLevels loadingScreen loadingScreenGUI engineConfigXML scriptsConfigXML '
               'notFoundBmp blackBmp nullBmp stippleMap notFoundModel notFoundMeshPSModel fontRoot '
               'geometricsMaterial ashesMaterial goboMaterial shaderIncludePaths defaultShaderPath '
               'defaultMfmPath defaultLightsPath terrainEffect lightOnlyEffect defaultFloorTexture '
               'decalEffect dxenum shadowsXML speedTreeXML graphicsSettingsXML'),
    'system/consoleFonts': 'font',
    'system/bloom': 'downSample colourScale gaussianBlur transfer',
    'system/meshParticles': 'solid additive blended',
    'gui': 'cursorsDefinitions',
    'environment': ('materialKinds floraXML skyXML skyDappleMap splodgeMaterial footprintMaterial '
                    'footprintThreshold floraMaterial floraShadowMaterial sunFlareMaterial '
                    'sunSplitMaterial skyDomeMaterial skyDomeVisual cloudsEffect billboardMaterial '
                    'billboardVisual fogGradientBmpName rainBmpName rainSplashParticles snowFlakesParticles '
                    'coldBreathParticles sunBmpName moonMaskBmpName moonBmpName sunFlareXML moonFlareXML '
                    'waterReflectBmpName waterNormalMap waterScreenFadeMap waterSimCookieMap waterEdgeMap '
                    'waterFoamMap waterSplashParticles waterImpactParticles waterEffect waterSimEffect '
                    'cloudEdgesBmpName cloudBodyBmpName lightningBmpName terrainTextureSpacing '
                    'defaultEditorSpace chunkParticleStagger'),
    'fx': 'shimmerMaterial shimmerVisual',
    'dummy': 'characterModel cData',
    'selectionfx': 'portal terrain prefix',
    'exporter': 'defaultMaterial',
    'editor': ('pointerModel positionGizmo positionGizmoObLock positionGizmoTrLock scaleGizmo radiusGizmo '
               'radiusGizmoSmall rotationGizmo graphLinkGizmo graphLinkDragGizmo graphAddGizmo '
               'linkTexture linkShader entityLinkTexture'),
}.items()}
_DIRECTORY = frozenset(('system/fontRoot', 'system/shaderIncludePaths', 'system/defaultShaderPath',
                        'system/defaultMfmPath', 'system/defaultLightsPath',
                        'environment/defaultEditorSpace', 'selectionfx/prefix'))
_DECIMAL = frozenset(('environment/footprintThreshold', 'environment/terrainTextureSpacing'))
_INTEGER = frozenset(('environment/chunkParticleStagger', 'environment/terrainTextureSpacing'))
_COMPONENT = rb'[a-z][a-z0-9_]{0,47}'
_DIR = re.compile(_COMPONENT + rb'(?:/' + _COMPONENT + rb'){1,6}/?')
_ASSET = re.compile(rb'(?:' + _COMPONENT + rb'/){0,6}' + _COMPONENT
                    + rb'\.(?:bmp|cdata|dds|font|fx|gui|mfm|model|png|tga|visual|xml)')
# These are spellings in data, not directories made available to the game.
_ASSET_FOLDERS = frozenset((b'maps gui environments environments/maps system/maps helpers/props '
                            b'system/materials helpers/maps/system shaders/std_effects shaders/decal '
                            b'system/data shaders/bloom system/models shaders/environment particles '
                            b'shaders/water helpers resources/shaders materials/template_mfms '
                            b'resources/models helpers/models resources/materials').split())
_DIR_TARGETS = frozenset((b'system/fonts/ shaders/std_effects/ materials/template_mfms helpers/lights '
                          b'helpers/spaces/pe resources/shaders/selection').split())
_BARE = {
    'system/engineConfigXML': (b'engine_config.xml',),
    'system/scriptsConfigXML': (b'scripts_config.xml',),
    'system/consoleFonts/font': tuple(b'system_tiny.font system_small.font system_medium.font system_large.font'.split()),
}
_NAME = re.compile(rb'[A-Za-z][A-Za-z0-9]{0,31}')
_U16_U32 = struct.Struct('<HI')


@dataclass
class Coverage:
    names: int
    sections: int = 0
    references: int = 0
    directories: int = 0
    decimals: int = 0
    integers: int = 0


def check_leaf(field, kind, value, stats):
    if kind == 2:
        need(field in _INTEGER and len(value) == 1 and 0 < value[0] < 128, 'unapproved packed integer')
        stats.integers += 1
        return
    need(kind == 1 and 0 < len(value) <= 128, 'unapproved packed leaf type or size')
    if field in _DECIMAL:
        need(re.fullmatch(rb'(?:0|[1-9][0-9]{0,2})\.[0-9]{1,3}', value), 'unapproved packed decimal')
        stats.decimals += 1
        return
    need(field not in _INTEGER, 'wrong scalar representation')
    is_dir = field in _DIRECTORY
    need((_DIR if is_dir else _ASSET).fullmatch(value), 'noncanonical packed reference')
    if is_dir:
        need(value in _DIR_TARGETS, 'unapproved packed directory')
        stats.directories += 1
    else:
        parent = value.rpartition(b'/')[0]
        if parent:
            need(parent in _ASSET_FOLDERS, 'unapproved packed reference directory')
        else:
            need(value in _BARE.get(field, ()), 'unapproved bare resource name')
        stats.references += 1


def check_packed(raw):
    need(0 < len(raw) <= MAX_FILE and raw.startswith(b'EN\xa1b\0'), 'wrong packed format or size')
    names = []
    cursor = 5
    while True:
        end = raw.find(b'\0', cursor, cursor + 33)
        need(end >= 0, 'invalid packed dictionary framing')
        name = raw[cursor:end]
        cursor = end + 1
        if not name:
            break
        need(len(names) < 128 and _NAME.fullmatch(name), 'invalid packed dictionary name or count')
        name = name.decode('ascii')
        need(not names or names[-1] < name, 'duplicate or unsorted packed dictionary')
        names.append(name)
    need(names, 'empty packed dictionary')
    used = set()
    stats = Coverage(len(names))
    edges = 0

    def section(start, stop, group, depth):
        nonlocal edges
        need(depth <= 3 and start + 6 <= stop, 'short or deeply nested packed section')
        count, own = _U16_U32.unpack_from(raw, start)
        body = start + 6 + 6 * count
        need(0 < count <= 128 and body <= stop and own == 0x10000000, 'invalid packed section header')
        edges += count
        need(edges <= 128, 'too many packed entries')
        stats.sections += 1
        prev = body
        seen = set()
        fonts = 0
        for pos in range(start + 6, body, 6):
            index, descriptor = _U16_U32.unpack_from(raw, pos)
            last = body + (descriptor & 0x0fffffff)
            kind = descriptor >> 28
            need(index < len(names) and prev < last <= stop, 'invalid packed index or extent')
            name = names[index]
            used.add(index)
            field = group + '/' + name if group else name
            if field == 'system/consoleFonts/font':
                fonts += 1
                need(fonts <= 4, 'too many font references')
            else:
                need(index not in seen, 'duplicate packed child')
            seen.add(index)
            if kind == 0:
                need(field in _LEAVES, 'unapproved packed group')
                section(prev, last, field, depth + 1)
            else:
                need(name in _LEAVES[group], 'unapproved packed field')
                need(last - prev <= 128, 'oversized packed leaf')
                check_leaf(field, kind, raw[prev:last], stats)
            prev = last
        need(prev == stop, 'unaccounted packed tail')

    section(cursor, len(raw), '', 1)
    need(len(used) == len(names), 'unused packed dictionary entry')
    return stats


class LocalGit:
    """Only used by the fixed tree/blob plumbing below. Bound stdout before buffering it."""
    def __init__(self):
        repo = Path.cwd().resolve()
        found = shutil.which('git.exe' if os.name == 'nt' else 'git')
        need(found and Path(found).is_absolute(), 'installed Git not found')
        git = Path(found).resolve()
        need(not git.is_relative_to(repo), 'Git must not be supplied by the input tree')
        self.cwd = git.parent  # not a guest-controlled executable or DLL search directory
        self.command = [str(git), '--no-pager', '--no-optional-locks', '--no-replace-objects',
                        '--no-lazy-fetch', '--literal-pathspecs', '--git-dir=' + str(repo / '.git')]
        self.env = {k: os.environ[k] for k in ('SYSTEMROOT',) if k in os.environ}
        self.env.update(PATH=str(git.parent), GIT_CONFIG_NOSYSTEM='1', GIT_CONFIG_GLOBAL=os.devnull,
                        GIT_TERMINAL_PROMPT='0', GIT_ALLOW_PROTOCOL='', GIT_NO_LAZY_FETCH='1',
                        GIT_NO_REPLACE_OBJECTS='1', GIT_OPTIONAL_LOCKS='0')

    def __call__(self, args, limit):
        with subprocess.Popen([*self.command, *args], cwd=self.cwd, env=self.env,
                              stdin=subprocess.DEVNULL, stdout=subprocess.PIPE, stderr=subprocess.DEVNULL) as p:
            # Killing the direct plumbing process also unblocks a pipe read if the object is unreadable.
            timer = threading.Timer(10, p.kill)
            timer.daemon = True
            timer.start()
            try:
                data = p.stdout.read(limit + 1)
                need(len(data) <= limit, 'oversized Git result')
                need(p.wait(timeout=10) == 0, 'pinned local Git object unavailable')
                return data
            finally:
                timer.cancel()
                if p.poll() is None:
                    p.kill()


def collect(git):
    listing = git(('ls-tree', '--full-tree', '-z', REVISION, '--', *(source_name(p) for p in PINS)), 1024)
    check_listing(listing)
    buffers, records = [], []
    for pin in PINS:
        raw = git(('cat-file', 'blob', pin.oid), pin.size)
        check_pin(pin, raw)  # No interpreting, logging or emitting an unpinned body.
        rec = {'origin': 'module' if pin is MODULE else pin.directory, 'name': pin.leaf,
               'bytes': pin.size, 'blob': pin.oid, 'sha256': pin.sha256}
        if pin is MODULE:
            check_paths(raw)
            rec['encoding'] = 'stock XML, committed LF'
            rec['root_order'] = ['res', 'big_res_packed']
            rec['prior_checkout_only'] = {'encoding': 'CRLF', 'bytes': 290, 'sha256': CHECKOUT_PATHS}
        else:
            rec['encoding'] = 'packed section v0'
            rec['coverage'] = asdict(check_packed(raw))
        buffers.append(raw)
        records.append(rec)
    return buffers, {'revision': REVISION, 'module': records[0], 'resource_catalog': records[1:]}


def byte_array(symbol, raw):
    rows = ['    ' + ', '.join(f'0x{x:02x}' for x in raw[i:i+16]) + ',' for i in range(0, len(raw), 16)]
    return '\n'.join([f'inline constexpr std::array<std::uint8_t, {len(raw)}> {symbol}{{', *rows, '};'])


def produce(mode, git):
    need(mode in ('header', 'report'), 'expected header or report')
    buffers, receipt = collect(git)
    if mode == 'report':
        return json.dumps(receipt, indent=2) + '\n'
    out = ['#pragma once', '', '#include "vfs_gate.hpp"', '', '#include <array>', '#include <cstdint>',
           '#include <span>', '', 'namespace whole::vfs_bootstrap {', 'namespace detail {']
    for pin, raw in zip(PINS, buffers, strict=True):
        out.append(byte_array(pin.directory + '_data', raw))
    out.extend(['}  // namespace detail', '', '// The module descriptor is not in either VfsGate scope.',
                'inline constexpr std::span<const std::uint8_t> module_paths_xml{detail::game_data};', '',
                f'inline constexpr std::array<VfsKey, {len(RESOURCES)}> keys{{{{'])
    for pin in RESOURCES:
        out.append(f'    {{VfsOrigin::{pin.directory}, "{pin.leaf}", VfsApproval::data}},')
    out.extend(['}};', f'inline constexpr std::array<std::span<const std::uint8_t>, {len(RESOURCES)}> payloads{{{{'])
    out.extend(f'    detail::{pin.directory}_data,' for pin in RESOURCES)
    out.extend(['}};', 'static_assert(VfsGate{keys}.valid());', '}  // namespace whole::vfs_bootstrap', ''])
    return '\n'.join(out)


def main():
    try:
        need(len(sys.argv) == 2 and sys.argv[1] in ('header', 'report'), 'expected header or report')
        output = produce(sys.argv[1], LocalGit())
        sys.stdout.buffer.write(output.encode('ascii'))  # no partial catalog on validation failure; fixed LF
    except (OSError, subprocess.SubprocessError):
        sys.exit('bootstrap catalog refused: local input/output unavailable')
    except Rejected as error:
        sys.exit('bootstrap catalog refused: ' + str(error))


if __name__ == '__main__':
    main()
