"""Admit a C++ throw expression's ThrowInfo, which holds relocated pointers.

A unit asks for this with "coff_throw_info": true. The function pushes the address of a compiler-made
__TI<n> record. That record, its array of catchable types, each catchable type and each type
descriptor are compared with retail: every byte outside a relocated pointer must be equal, and the
pointers between those records are followed on both sides. The record then becomes an external
reference that takes its retail address from link_bindings.
"""
import struct

from images import file_pe_data
from link_x86 import region, symbol_index

FOLLOWED = (b"__CTA", b"__CT??_R0", b"??_R0")


def check_throw_info(unit):
    if (unit["coff_throw_info"] is not True or not isinstance(unit.get("rebuilt_symbol"), str)
            or not isinstance(unit.get("link_bindings"), dict)
            or {"ltcg_link", "coff_switch_tail", "rebuilt_offset", "rebuilt_storage_class"}.intersection(unit)):
        raise ValueError("COFF throw info needs a named function with link bindings")


def _relocations(obj, section):
    header = 20 + 40 * (section - 1)
    size, start, relocs = struct.unpack_from("<III", obj, header + 16)
    count, = struct.unpack_from("<H", obj, header + 32)
    return region(obj, start, size), list(struct.iter_unpack("<IIH", region(obj, relocs, count * 10)))


def compare_record(obj, symbols, index, address, original, seen):
    """Compare one record with retail, and whatever other records it points to."""
    name, value, section, kind, storage = symbols[index]
    if seen.setdefault(index, address) != address:
        raise ValueError("throw info refers to one record at two retail addresses")
    if section < 1 or value or kind or storage != 2:
        raise ValueError(f"throw info record {name.decode('latin-1')} is not defined at the start of its own data")
    flags, = struct.unpack_from("<I", obj, 20 + 40 * (section - 1) + 36)
    if flags & 0x20 or not flags & 0x40:
        raise ValueError("throw info must be initialized data")
    body, relocations = _relocations(obj, section)
    retail = file_pe_data(original, address, len(body))
    ours, theirs, follow = bytearray(body), bytearray(retail), []
    for position, target, relocation in relocations:
        if relocation != 6 or position + 4 > len(body) or body[position:position + 4] != bytes(4):
            raise ValueError("throw info holds only plain absolute pointers")
        pointer, = struct.unpack_from("<I", retail, position)
        if not pointer:
            raise ValueError("retail throw info lacks a pointer")
        theirs[position:position + 4] = bytes(4)
        if symbols[target][0].startswith(FOLLOWED):
            follow.append((target, pointer))
    if ours != theirs:
        raise ValueError(f"throw info record {name.decode('latin-1')} differs from retail")
    for target, pointer in follow:
        if (target, pointer) not in seen.items():
            compare_record(obj, symbols, target, pointer, original, seen)


def with_throw_info(obj, unit, original):
    """Return the object with the checked ThrowInfo symbols rewritten as external references."""
    check_throw_info(unit)
    if original is None:
        raise ValueError("throw info needs the retail image")
    _, symbols, functions, section_functions, _ = symbol_index(bytes(obj))
    matches = functions.get(unit["rebuilt_symbol"].encode("ascii"), ())
    if len(matches) != 1 or section_functions[matches[0]] != 1:
        raise ValueError("expected one complete COFF function")
    table, = struct.unpack_from("<I", obj, 8)
    result, seen = bytearray(obj), {}
    for _, index, relocation in _relocations(obj, matches[0])[1]:
        name, _, section, _, _ = symbols[index]
        if not name.startswith(b"__TI") or section < 1:
            continue
        binding = unit["link_bindings"].get(name.decode("ascii"))
        if relocation != 6 or binding is None:
            raise ValueError(f"missing link address for {name.decode('ascii')}")
        compare_record(obj, symbols, index, binding["va"], original, seen)
        struct.pack_into("<h", result, table + 18 * index + 12, 0)
    if not seen:
        raise ValueError("the function throws nothing")
    return bytes(result)
