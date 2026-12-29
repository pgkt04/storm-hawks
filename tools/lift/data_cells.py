"""Independent observation grammar for emitted import-address loads, not calls."""

# PC -> (owner, original read-only IAT slot, generated pointer-load boundary).
# Each A1 defines EAX. The following dereference is always a separate site.
CELLS = {
    0x694de2: (0x694ce9, 0x8a453c, 'load_command_cell'),
    0x401751: (0x401750, 0x8a434c, 'load_npos_cell'),
    0x4017c1: (0x4017c0, 0x8a434c, 'load_npos_cell'),
    0x401821: (0x401820, 0x8a434c, 'load_npos_cell'),
    0x8974b0: (0x8974b0, 0x8a434c, 'load_npos_cell'),
}


def statement(pc):
    if pc not in CELLS:
        raise ValueError(f'{pc:#x}: unknown data import')
    return f'{CELLS[pc][2]}(m,{pc:#x});'
