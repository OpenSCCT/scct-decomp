"""Admit references to the empty narrow literal, "", in objects of the earlier compilers.

VC6 pools string literals under names of their own, ??_C@_0<length>..., in writable data. The
literal "" holds one zero byte, so the compiler reserves it in a .bss COMDAT without file contents,
and link_x86.py, which compares a literal's bytes with retail, finds none to read.

A unit asks for this with "coff_empty_literals": true. For every such literal the function refers to:

- the symbol must be ??_C@_00..., the name of a narrow literal of length zero, at the start of its
  contribution;
- the contribution must be one byte of uninitialized, writable data in a COMDAT, without relocations;
- each reference must be an absolute one with a zero addend, so it is the literal's address itself;
- retail must hold one zero byte at the bound address, in file-backed writable data, at an address
  with the alignment that the object asks for.

The symbol then becomes an external reference that takes its retail address from link_bindings.
"""
import struct

from images import initialized_pe_data
from link_x86 import region, symbol_index

NAME = b"??_C@_00"


def check_empty_literals(unit):
    if (unit["coff_empty_literals"] is not True or not isinstance(unit.get("rebuilt_symbol"), str)
            or not isinstance(unit.get("link_bindings"), dict)
            or {"ltcg_link", "coff_switch_tail", "rebuilt_offset", "rebuilt_storage_class",
                "coff_unwind_section"}.intersection(unit)):
        raise ValueError("COFF empty literals need a named function with link bindings")


def check_literal(obj, sections, symbol, address, original):
    """Compare one compiled empty literal with the retail byte at address."""
    name, value, section, kind, storage = symbol
    if value or kind or storage != 2 or not 1 <= section <= sections or not name.endswith(b"@"):
        raise ValueError("an empty literal must start a data contribution of its own")
    header = 20 + 40 * (section - 1)
    size, start, table = struct.unpack_from("<III", obj, header + 16)
    relocations, _, flags = struct.unpack_from("<HHI", obj, header + 32)
    if (obj[header:header + 8].rstrip(b"\0") != b".bss" or flags & 0xe00010e0 != 0xc0001080
            or size != 1 or start or table or relocations):
        raise ValueError("an empty literal must be one byte of an uninitialized writable data COMDAT")
    alignment = flags >> 20 & 15
    if not alignment or type(address) is not int or address % (1 << alignment - 1):
        raise ValueError("an empty literal needs an aligned retail address")
    if initialized_pe_data(original, address, 1, writable=True) != b"\0":
        raise ValueError(f"the literal {name.decode('latin-1')} is not empty in retail")


def with_empty_literals(obj, unit, original):
    """Return the object with the checked literals rewritten as external references."""
    check_empty_literals(unit)
    if original is None:
        raise ValueError("empty literals need the retail image")
    sections, symbols, functions, section_functions, _ = symbol_index(bytes(obj))
    matches = functions.get(unit["rebuilt_symbol"].encode("ascii"), ())
    if len(matches) != 1 or section_functions[matches[0]] != 1:
        raise ValueError("expected one complete COFF function")
    header = 20 + 40 * (matches[0] - 1)
    size, start, relocs = struct.unpack_from("<III", obj, header + 16)
    count, = struct.unpack_from("<H", obj, header + 32)
    body = region(obj, start, size)
    table, = struct.unpack_from("<I", obj, 8)
    result, seen = bytearray(obj), set()
    for at, index, kind in struct.iter_unpack("<IIH", region(obj, relocs, count * 10)):
        name, _, section, _, _ = symbols[index]
        if not name.startswith(NAME) or section < 1:
            continue
        if struct.unpack_from("<I", obj, 20 + 40 * (section - 1) + 20)[0]:
            continue                    # a literal with file contents: link_x86.py compares those
        binding = unit["link_bindings"].get(name.decode("ascii"))
        if binding is None:
            raise ValueError(f"missing link address for {name.decode('ascii')}")
        if kind != 6 or region(body, at, 4) != bytes(4):
            raise ValueError("an empty literal is referred to by its own absolute address")
        if index not in seen:
            check_literal(obj, sections, symbols[index], binding["va"], original)
            struct.pack_into("<h", result, table + 18 * index + 12, 0)
            seen.add(index)
    if not seen:
        raise ValueError("the function refers to no empty literal without file contents")
    return bytes(result)
