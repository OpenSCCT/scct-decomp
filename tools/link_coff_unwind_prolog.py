"""Find the unwind section of a function that sets up its exception frame through __EH_prolog.

At /O1 the compilers before VC7.1 do not push the frame handler stub. They load it, mov eax, offset
$L, and call the C runtime's __EH_prolog, which builds the frame from EAX. link_coff_unwind.py finds a
section through push offset $L alone. A unit for such a section has "coff_unwind_prolog": true beside
"coff_unwind_section": true.

The function must hold exactly one mov eax with the absolute address of a private label outside the
function, directly before a relative call to the undefined external __EH_prolog, and it must push no
such label anywhere. In a copy of the object the one instruction then gets the opcode of push imm32,
which has the same length and operand. link_coff_unwind.py does the rest unchanged: it checks the
stub, the FuncInfo and every unwind action, and links the section. The function's own code, the only
bytes that this copy changes, is no part of the unit.
"""
import struct

from link_coff_unwind import check_unwind_section
from link_x86 import region, symbol_index

PROLOG = (b"__EH_prolog", 0, 0, 0x20, 2)


def check_unwind_prolog(unit):
    if unit["coff_unwind_prolog"] is not True or "coff_unwind_section" not in unit:
        raise ValueError("a frame set up by __EH_prolog belongs to a COFF unwind section")
    return check_unwind_section(unit)


def with_unwind_prolog(obj, unit):
    """Return the object with the function's mov eax, offset stub written as push offset stub."""
    owner = check_unwind_prolog(unit)
    _, symbols, functions, section_functions, _ = symbol_index(bytes(obj))
    matches = functions.get(owner, ())
    if len(matches) != 1 or section_functions[matches[0]] != 1:
        raise ValueError("expected one complete COFF function that owns the unwind section")
    header = 20 + 40 * (matches[0] - 1)
    size, start, relocs = struct.unpack_from("<III", obj, header + 16)
    count, = struct.unpack_from("<H", obj, header + 32)
    body = region(obj, start, size)
    fields = {at: (index, kind) for at, index, kind in struct.iter_unpack("<IIH", region(obj, relocs, count * 10))}
    if len(fields) != count:
        raise ValueError("repeated relocation in the function that owns the unwind section")
    sites = []
    for at, (index, kind) in fields.items():
        name, _, section, symbol_kind, storage = symbols[index]
        if (kind != 6 or not at or storage != 6 or symbol_kind or not name.startswith(b"$L")
                or section < 1 or section == matches[0]):
            continue
        if body[at - 1] == 0x68:
            raise ValueError("the function pushes its frame handler stub: it needs no __EH_prolog form")
        call, relative = fields.get(at + 5, (None, 0))
        if (body[at - 1] == 0xb8 and body[at:at + 5] == bytes(4) + b"\xe8" and body[at + 5:at + 9] == bytes(4)
                and relative == 0x14 and symbols[call] == PROLOG):
            sites.append(at)
    if len(sites) != 1:
        raise ValueError("expected one frame handler stub that the function hands to __EH_prolog")
    result = bytearray(obj)
    result[start + sites[0] - 1] = 0x68
    return bytes(result)
