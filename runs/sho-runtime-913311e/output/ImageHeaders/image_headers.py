"""Emit only the six PE32 scalar reads in the pinned W5 C initializer."""

from hashlib import sha256
from typing import NamedTuple


IMAGE_SHA256 = '9ea1b79474ee430141b8da1064b347d5e95c1a5b7175d31fe20b6d82d2ce56dd'
IMAGE_SIZE = 6651904
IMAGE_BASE = 0x400000


class Field(NamedTuple):
    name: str
    pc: int
    va: int
    raw: bytes

    @property
    def value(self):
        return int.from_bytes(self.raw, 'little')


def _pe32_fields(image: bytes) -> tuple[Field, ...]:
    """Structural reader. Never use as a production entry in place of fields()."""
    def take(offset, width):
        if offset < 0 or offset + width > len(image):
            raise ValueError('truncated PE field')
        return image[offset:offset + width]

    def uint(offset, width):
        return int.from_bytes(take(offset, width), 'little')

    pe = uint(0x3c, 4)
    if take(0, 2) != b'MZ' or pe < 0x40 or take(pe, 4) != b'PE\0\0':
        raise ValueError('invalid DOS or NT header')
    opt = pe + 24
    opt_size = uint(pe + 20, 2)
    if uint(pe + 4, 2) != 0x14c or uint(opt, 2) != 0x10b:
        raise ValueError('requires i386 PE32')
    header_size = uint(opt + 60, 4)
    if opt_size < 96 or not opt + opt_size <= header_size <= len(image):
        raise ValueError('invalid optional header extent')
    if uint(opt + 28, 4) != IMAGE_BASE:
        raise ValueError('unexpected preferred guest base')
    count = uint(opt + 92, 4)
    if not 14 < count <= (opt_size - 96) // 8:
        raise ValueError('COM descriptor directory slot not present')

    # Indexed W5 00690000 member: two absolute reads, then EAX=e_lfanew
    # in [EAX + 400000h/{+18h,+74h,+E8h}]. Only PE32 branch is backed.
    def field(name, pc, offset, width):
        return Field(name, pc, IMAGE_BASE + offset, take(offset, width))

    return (
        field('e_magic', 0x694ec8, 0, 2),
        field('e_lfanew', 0x694ed7, 0x3c, 4),
        field('Signature', 0x694edc, pe, 4),
        field('Magic', 0x694ee8, opt, 2),
        field('NumberOfRvaAndSizes', 0x694f12, opt + 92, 4),
        field('COM_DESCRIPTOR.VirtualAddress', 0x694f1d, opt + 96 + 14 * 8, 4),
    )


def fields(image: bytes) -> tuple[Field, ...]:
    if type(image) is not bytes or len(image) != IMAGE_SIZE or sha256(image).hexdigest() != IMAGE_SHA256:
        raise ValueError('expected the pinned W5 PE32 image')
    return _pe32_fields(image)


def _render(rows: tuple[Field, ...]) -> str:
    entries = ''.join(f'    {{{r.pc:#x}u, {r.va:#x}u, {len(r.raw)}u, {r.value:#x}u}},\n' for r in rows)
    return ('''// Generated PE data fields, not an image mapping or instruction implementation.
#pragma once

#include "header_field_view.hpp"

namespace whole {
namespace header_detail {
inline constexpr HeaderField observed[] = {
''' + entries + '''};
}  // namespace header_detail

[[nodiscard]] constexpr std::optional<std::uint32_t> load_observed_header(
        std::uint32_t pc, std::uint64_t address, unsigned width) noexcept {
    return header_detail::read_field(header_detail::observed, pc, address, width);
}
}  // namespace whole
''')


def generate(image: bytes) -> str:
    """Pure, fail-closed entry. Result is ASCII observed_header_fields.hpp."""
    return _render(fields(image))


def _receipt(rows):
    lines = ['site\tfield\tva\tfile_offset\twidth\tbytes_hex\tvalue']
    lines.extend(f'{r.pc:#x}\t{r.name}\t{r.va:#x}\t{r.va - IMAGE_BASE:#x}\t'
                 f'{len(r.raw)}\t{r.raw.hex()}\t{r.value:#x}' for r in rows)
    return '\n'.join(lines) + '\n'


if __name__ == '__main__':
    import argparse
    from pathlib import Path

    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('image', type=Path)
    p.add_argument('output_dir', type=Path, help='existing private destination')
    a = p.parse_args()
    rows = fields(a.image.read_bytes())
    (a.output_dir / 'observed_header_fields.hpp').write_bytes(_render(rows).encode('ascii'))
    (a.output_dir / 'expected_fields.tsv').write_bytes(_receipt(rows).encode('ascii'))
