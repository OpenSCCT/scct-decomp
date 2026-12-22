"""Admit two compiler-made code addresses that the plain COFF linker does not take.

A unit asks for this with "coff_code_labels": true. In a copy of the object, for the unit's own
section only:

- a catch block's resume address, mov eax, $L; ret, where VC7.0 writes the label with storage
  class 6 (IMAGE_SYM_CLASS_LABEL), is relabelled as the section-local label it is;
- the destructor of a function-local static, registered by address with push offset _$E<n>, becomes
  an external reference, which needs a retail address in link_bindings like every other one.

Every relocated byte is still compared with retail afterwards.
"""
import struct

from link_x86 import region, symbol_index


def check_code_labels(unit):
    if (unit["coff_code_labels"] is not True or not isinstance(unit.get("rebuilt_symbol"), str)
            or not isinstance(unit.get("link_bindings"), dict)
            or {"ltcg_link", "coff_switch_tail", "rebuilt_offset", "rebuilt_storage_class"}.intersection(unit)):
        raise ValueError("COFF code labels need a named function with link bindings")


def with_code_labels(obj, unit):
    """Return the object with those symbols rewritten; a unit that has neither is an error."""
    check_code_labels(unit)
    sections, symbols, functions, section_functions, _ = symbol_index(bytes(obj))
    matches = functions.get(unit["rebuilt_symbol"].encode("ascii"), ())
    if len(matches) != 1 or section_functions[matches[0]] != 1:
        raise ValueError("expected one complete COFF function")
    section = matches[0]
    header = 20 + 40 * (section - 1)
    size, start, relocs = struct.unpack_from("<III", obj, header + 16)
    count, = struct.unpack_from("<H", obj, header + 32)
    table, = struct.unpack_from("<I", obj, 8)
    body = region(obj, start, size)
    result, changed = bytearray(obj), 0
    for position, index, relocation in struct.iter_unpack("<IIH", region(obj, relocs, count * 10)):
        name, value, owner, kind, storage = symbols[index]
        entry = table + 18 * index
        if relocation != 6 or not 1 <= position or position + 5 > size or body[position:position + 4] != bytes(4):
            continue
        if (body[position - 1] == 0xb8 and body[position + 4] == 0xc3 and storage == 6 and kind == 0
                and owner == section and value < size and name.startswith(b"$L") and name[2:].isdigit()):
            result[entry + 16] = 3
            changed += 1
        elif (body[position - 1] == 0x68 and storage == 3 and kind == 0x20 and value == 0
                and owner != section and 1 <= owner <= sections and section_functions[owner] == 1
                and name.startswith(b"_$E") and name[3:].isdigit()):
            flags, = struct.unpack_from("<I", obj, 20 + 40 * (owner - 1) + 36)
            if flags & 0x20000020 != 0x20000020:
                raise ValueError("a registered destructor must be code")
            struct.pack_into("<hHB", result, entry + 12, 0, 0, 2)
            changed += 1
    if not changed:
        raise ValueError("the function has no such code label")
    return bytes(result)
