"""Admit references to C++ type descriptors, which dynamic_cast and typeid pass to the runtime.

A unit asks for this with "coff_type_descriptors": true. A type descriptor, ??_R0<type>@8, is a
writable data COMDAT that the object defines: a relocated pointer to type_info's virtual function
table, a zero word for the undecorated name, and the decorated type name. For every descriptor the
function refers to:

- the compiled record must have exactly that form, and hold the name its own symbol spells;
- the retail bytes at the bound address must be the same record, in initialized writable data;
- the pointer in the retail record must be type_info's table. That table is recognised without a
  recorded address: the complete object locator before it names a descriptor of the class
  type_info, which in turn points back to the table.

The symbol then becomes an external reference that takes its retail address from link_bindings.
"""
import struct

from images import file_pe_data, initialized_pe_data, readonly_pe_data
from link_x86 import region, symbol_index

TYPE_INFO_TABLE = b"??_7type_info@@6B@"
TYPE_INFO_NAME = b".?AVtype_info@@\0"


def check_type_descriptors(unit):
    if (unit["coff_type_descriptors"] is not True or not isinstance(unit.get("rebuilt_symbol"), str)
            or not isinstance(unit.get("link_bindings"), dict)
            or {"ltcg_link", "coff_switch_tail", "rebuilt_offset", "rebuilt_storage_class"}.intersection(unit)):
        raise ValueError("COFF type descriptors need a named function with link bindings")


def _section(obj, section):
    header = 20 + 40 * (section - 1)
    size, start, relocs = struct.unpack_from("<III", obj, header + 16)
    count, _, flags = struct.unpack_from("<HHI", obj, header + 32)
    return region(obj, start, size), list(struct.iter_unpack("<IIH", region(obj, relocs, count * 10))), flags


def check_type_info_table(original, table):
    """Require that the retail table at this address is the virtual function table of type_info."""
    locator, first = struct.unpack("<II", readonly_pe_data(original, table - 4, 8))
    signature, offset, displacement, descriptor = struct.unpack("<4I", readonly_pe_data(original, locator, 16))
    if signature or offset or displacement:
        raise ValueError("expected the primary complete object locator of type_info")
    expected = struct.pack("<II", table, 0) + TYPE_INFO_NAME
    if initialized_pe_data(original, descriptor, len(expected), writable=True) != expected:
        raise ValueError("the descriptor's table does not belong to type_info")
    file_pe_data(original, first, 1)


def check_descriptor(obj, sections, symbols, index, address, original):
    """Compare one compiled descriptor with the retail record at address."""
    name, value, section, kind, storage = symbols[index]
    if value or kind or storage != 2 or not 1 <= section <= sections or not name.endswith(b"@8") or len(name) < 8:
        raise ValueError("a type descriptor must start a data contribution of its own")
    body, relocations, flags = _section(obj, section)
    if flags & 0xe00010e0 != 0xc0001040:
        raise ValueError("a type descriptor must be an initialized writable data COMDAT")
    if body != bytes(8) + b"." + name[5:-2] + b"\0":
        raise ValueError(f"the type descriptor does not hold the name {name.decode('latin-1')} spells")
    if (len(relocations) != 1 or relocations[0][0] != 0 or relocations[0][2] != 6
            or symbols[relocations[0][1]] != (TYPE_INFO_TABLE, 0, 0, 0, 2)):
        raise ValueError("a type descriptor must begin with a pointer to type_info's table")
    if type(address) is not int or address % 4:
        raise ValueError("a type descriptor needs an aligned retail address")
    retail = initialized_pe_data(original, address, len(body), writable=True)
    if retail[4:] != body[4:]:
        raise ValueError(f"type descriptor {name.decode('latin-1')} differs from retail")
    check_type_info_table(original, struct.unpack_from("<I", retail)[0])


def with_type_descriptors(obj, unit, original):
    """Return the object with the checked descriptors rewritten as external references."""
    check_type_descriptors(unit)
    if original is None:
        raise ValueError("type descriptors need the retail image")
    sections, symbols, functions, section_functions, _ = symbol_index(bytes(obj))
    matches = functions.get(unit["rebuilt_symbol"].encode("ascii"), ())
    if len(matches) != 1 or section_functions[matches[0]] != 1:
        raise ValueError("expected one complete COFF function")
    table, = struct.unpack_from("<I", obj, 8)
    result, seen = bytearray(obj), set()
    for _, index, relocation in _section(obj, matches[0])[1]:
        name, _, section, _, _ = symbols[index]
        if not name.startswith(b"??_R0") or section < 1 or index in seen:
            continue
        binding = unit["link_bindings"].get(name.decode("ascii"))
        if relocation != 6 or binding is None:
            raise ValueError(f"missing link address for {name.decode('ascii')}")
        check_descriptor(obj, sections, symbols, index, binding["va"], original)
        struct.pack_into("<h", result, table + 18 * index + 12, 0)
        seen.add(index)
    if not seen:
        raise ValueError("the function refers to no type descriptor")
    return bytes(result)
