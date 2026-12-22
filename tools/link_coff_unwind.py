"""Link the unwind section that VC6 and VC7.0 emit beside a C++ function with an exception frame.

VC7.1 names the frame handler stub at the end of such a .text$x section __ehhandler$<function>, and
link_x86.py takes the section by that name. The earlier compilers leave the stub under a private $L
label (storage class 6). A unit for such a section names it as VC7.1 would, "rebuilt_symbol":
"__ehhandler$<function>", and asks for this module with "coff_unwind_section": true.

The section is found through the function: it is the one whose last ten bytes, mov eax, <FuncInfo>;
jmp __CxxFrameHandler, the function installs with push offset $L. The stub's FuncInfo is compared
with the retail record at its bound address: the same magic number and counts, the same try ranges,
and an unwind map whose actions are the same funclets of this very section. In a copy of the object
the label then becomes a function symbol for the whole section, and link_x86.py links it as usual.
"""
import struct

from images import file_pe_data
from link_x86 import handler_stub, link_function, region, symbol_index

PREFIX = "__ehhandler$"
ALIAS = b"?unwind"      # eight bytes at most, so that it fits a COFF symbol entry
MAGIC = 0x19930520
STATE_LIMIT = 0x4000


def check_unwind_section(unit):
    name = unit.get("rebuilt_symbol")
    if (unit["coff_unwind_section"] is not True or not isinstance(name, str) or not name.startswith(PREFIX)
            or len(name) == len(PREFIX) or not isinstance(unit.get("link_bindings"), dict)
            or {"ltcg_link", "coff_switch_tail", "rebuilt_offset", "rebuilt_storage_class", "coff_alignment",
                "coff_private_strings", "coff_readonly_strings", "coff_rtti_vtable", "coff_code_labels",
                "coff_throw_info", "coff_type_descriptors"}.intersection(unit)):
        raise ValueError("a COFF unwind section needs a frame handler's name and link bindings alone")
    return name[len(PREFIX):].encode("ascii")


class _Section:
    def __init__(self, obj, number):
        header = 20 + 40 * (number - 1)
        size, start, relocs = struct.unpack_from("<III", obj, header + 16)
        count, = struct.unpack_from("<H", obj, header + 32)
        self.name = obj[header:header + 8].rstrip(b"\0")
        self.body = region(obj, start, size)
        self.fields = {}
        for at, index, kind in struct.iter_unpack("<IIH", region(obj, relocs, count * 10)):
            if at in self.fields or at + 4 > size:
                raise ValueError("invalid or repeated relocation beside an unwind section")
            self.fields[at] = index, kind


def _pointer(section, symbols, at):
    """The (section number, offset) that an absolute pointer field of the object refers to, or None."""
    value, = struct.unpack_from("<I", section.body, at)
    if at not in section.fields:
        if value:
            raise ValueError("an exception table pointer lacks its relocation")
        return None
    index, kind = section.fields[at]
    if kind != 6 or symbols[index][2] < 1:
        raise ValueError("an exception table pointer must refer to this object")
    return symbols[index][2], symbols[index][1] + value


def check_func_info(obj, symbols, place, unwind, address, retail, original):
    """Compare a FuncInfo and its unwind map with retail. unwind is the section placed at address."""
    tables = _Section(obj, place[0])
    if tables.name != b".xdata$x" or place[1] + 28 > len(tables.body):
        raise ValueError("the frame handler stub must load a FuncInfo record")
    ours = struct.unpack_from("<7I", tables.body, place[1])
    theirs = struct.unpack("<7I", file_pe_data(original, retail, 28))
    if ours[0] != MAGIC or ours[1] > STATE_LIMIT or any(ours[k] != theirs[k] for k in (0, 1, 3, 5)):
        raise ValueError("the FuncInfo differs from retail")
    for pointer, count, width in ((2, ours[1], 8), (4, ours[3], 20)):
        table = _pointer(tables, symbols, place[1] + 4 * pointer)
        if not count and table is None and not theirs[pointer]:
            continue
        if table is None or table[0] != place[0] or not count:
            raise ValueError("a FuncInfo table is missing")
        for k in range(count):
            at = table[1] + width * k
            row = region(tables.body, at, width)
            retail_row = file_pe_data(original, theirs[pointer] + width * k, width)
            # An unwind map row is (next state, action); a try block row is three states, the
            # number of its catch clauses and their address.
            if row[:width - 4] != retail_row[:width - 4]:
                raise ValueError("a FuncInfo table differs from retail")
            if width == 8:
                action = _pointer(tables, symbols, at + 4)
                if action is not None and action[0] != unwind:
                    raise ValueError("an unwind action lies outside the unwind section")
                expected = 0 if action is None else address + action[1]
                if struct.unpack_from("<I", retail_row, 4)[0] != expected:
                    raise ValueError("an unwind action differs from retail")


def link_unwind_section(obj, unit, address, original, **readers):
    """Return the whole unwind section of the unit's function, linked at its retail address."""
    owner = check_unwind_section(unit)
    if original is None:
        raise ValueError("an unwind section needs the retail image")
    sections, symbols, functions, section_functions, _ = symbol_index(bytes(obj))
    matches = functions.get(owner, ())
    if len(matches) != 1 or section_functions[matches[0]] != 1:
        raise ValueError("expected one complete COFF function that owns the unwind section")
    function = _Section(obj, matches[0])
    stubs = set()
    for at, (index, kind) in function.fields.items():
        name, value, section, symbol_kind, storage = symbols[index]
        if (kind == 6 and at and function.body[at - 1] == 0x68 and function.body[at:at + 4] == bytes(4)
                and storage == 6 and symbol_kind == 0 and name.startswith(b"$L") and name[2:].isdigit()
                and section != matches[0] and 1 <= section <= sections and handler_stub(obj, section, value)):
            stubs.add(index)
    if len(stubs) != 1:
        raise ValueError("expected the function to install one frame handler stub")
    index, = stubs
    _, value, number, _, _ = symbols[index]
    if section_functions[number]:
        raise ValueError("the unwind section holds a named function")
    section = _Section(obj, number)
    if section.fields.get(value + 1, (0, 0))[1] != 6 or section.fields.get(value + 6, (0, 0))[1] != 0x14:
        raise ValueError("the frame handler stub lacks its relocations")
    info = section.fields[value + 1][0]
    info_name = symbols[info][0].decode("ascii")
    handler = symbols[section.fields[value + 6][0]]
    if handler != (b"___CxxFrameHandler", 0, 0, 0x20, 2):
        raise ValueError("the stub must enter the C++ frame handler")
    if section.body[value + 1:value + 5] != bytes(4) or info_name not in unit["link_bindings"]:
        raise ValueError(f"missing link address for {info_name}")
    _, offset, tables, _, _ = symbols[info]
    if tables < 1:
        raise ValueError("the frame handler stub must load a FuncInfo record")
    check_func_info(obj, symbols, (tables, offset), number, address, unit["link_bindings"][info_name]["va"], original)
    view = bytearray(obj)
    table, = struct.unpack_from("<I", obj, 8)
    struct.pack_into("<8sIhHB", view, table + 18 * index, ALIAS, 0, number, 0x20, 3)
    return link_function(view, ALIAS.decode(), len(section.body), address, unit["link_bindings"], **readers)
