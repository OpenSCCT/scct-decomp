"""Validate the byte-indexed switches that link_case_selectors.py does not decode.

A linked unit lists them as "case_dispatches": {selector symbol: jump table symbol}. The function
holds, in the rebuilt image and in retail alike,

    [lea  bound, [index - low]]            only when the lookup uses the unadjusted index
    cmp   bound, imm8 or imm32
    ...                                    instructions that leave EFLAGS and the index alone
    ja    default                          short or near, inside the function
    movzx entry, byte ptr [index + selector]
    jmp   [entry*4 + table]

The compare gives the number of selector bytes. They must directly follow the jump table, name only
entries of that table, and be equal in both images. With the lea, the operand is the selector's
address less low, so the record binds that lower address and the bytes are read at address + low.
A recorded "selector_lengths" entry must equal the number that retail's compare gives.
"""
import struct

from images import pe_file_sections

WINDOW = 64     # how far before the branch the compare may stand
ESP = 4


def _operand(code, at):
    """The length of a ModRM operand (with SIB and displacement) at code[at], and its ModRM byte."""
    modrm = code[at]
    mod, rm, length = modrm >> 6, modrm & 7, 1
    if mod == 3:
        return length, modrm
    if rm == ESP:
        length += 1
        if mod == 0 and code[at + 1] & 7 == 5:
            length += 4
    elif mod == 0 and rm == 5:
        length += 4
    return length + (0, 1, 4)[mod], modrm


def neutral(code, at):
    """The end of the instruction at code[at] and the register it writes, or None.

    Only instructions that never change EFLAGS are listed: mov, movzx, movsx, lea, push and the
    x87 operations other than those that compare into EFLAGS or are read from them. An 8-bit or
    16-bit register counts as the 32-bit register that holds it."""
    word = code[at] == 0x66
    at += word
    op = code[at]
    if 0x50 <= op <= 0x57:
        return at + 1, ESP
    if 0xb8 <= op <= 0xbf:
        return at + 1 + (2 if word else 4), op & 7
    if 0xb0 <= op <= 0xb7 and not word:
        return at + 2, op & 3
    if 0xa0 <= op <= 0xa3:
        return at + 5, 0 if op < 0xa2 else None     # mov between eax or al and an absolute address
    if op == 0x0f and code[at + 1] in (0xb6, 0xb7, 0xbe, 0xbf):
        length, modrm = _operand(code, at + 2)
        return at + 2 + length, modrm >> 3 & 7
    if op in (0x88, 0x89, 0x8a, 0x8b, 0x8d, 0xc6, 0xc7):
        length, modrm = _operand(code, at + 1)
        register, rm = modrm >> 3 & 7, modrm & 7
        end, narrow = at + 1 + length, op in (0x88, 0x8a, 0xc6)
        if op == 0x8d:
            return None if modrm >= 0xc0 else (end, register)
        if op in (0x8a, 0x8b):
            return end, register & 3 if narrow else register
        if op in (0xc6, 0xc7):
            if register:
                return None
            end += 1 if narrow else 2 if word else 4
        return end, None if modrm < 0xc0 else rm & 3 if narrow else rm
    if 0xd8 <= op <= 0xdf and not word:
        length, modrm = _operand(code, at + 1)
        if modrm >= 0xc0 and op in (0xda, 0xdb, 0xdf):
            return None     # fcmovcc, fcomi and fucomi, and fnstsw ax
        return at + 1 + length, None
    return None


def _bounds(code, branch, index):
    """The (maximum, low) of the one bounds compare whose flags reach the branch with index intact."""
    found = []
    for start in range(max(0, branch - WINDOW), branch - 1):
        at, low, bound = start, 0, None
        if code[at] == 0x8d:    # lea bound, [index + disp8 or disp32]
            modrm = code[at + 1]
            if modrm >> 6 not in (1, 2) or modrm & 7 != index or index == ESP:
                continue
            bound, wide = modrm >> 3 & 7, modrm >> 6 == 2
            low = -struct.unpack_from("<i" if wide else "<b", code, at + 2)[0]
            at += 6 if wide else 3
            if bound == index:
                continue        # the lookup would use the adjusted value: the compare alone describes it
        if at + 3 > branch:
            continue
        if code[at] == 0x83 and code[at + 1] & 0xf8 == 0xf8:
            register, maximum, at = code[at + 1] & 7, code[at + 2], at + 3
            if maximum >= 0x80:
                continue
        elif code[at] == 0x81 and code[at + 1] & 0xf8 == 0xf8 and at + 6 <= branch:
            register, maximum, at = code[at + 1] & 7, struct.unpack_from("<I", code, at + 2)[0], at + 6
        elif code[at] == 0x3d and at + 5 <= branch:
            register, maximum, at = 0, struct.unpack_from("<I", code, at + 1)[0], at + 5
        else:
            continue
        if register != (index if bound is None else bound):
            continue
        while at < branch:
            step = neutral(code, at)
            if step is None or step[1] == index:
                break
            at = step[0]
        if at == branch:
            found.append((maximum, low))
    if len(found) != 1:
        raise ValueError("case dispatch needs one unsigned bounds compare that reaches its branch")
    return found[0]


def selector_data(image, address, size, site, operand, table, entries):
    """The selector bytes of the dispatch whose lookup operand is at address + site."""
    for _, offset, length, base, flags in pe_file_sections(image):
        if flags & 0xe0000020 == 0x60000020 and base <= address < address + size <= table < base + length:
            break
    else:
        raise ValueError("case dispatch and its tables must share one read-execute code section")
    # The slack keeps the decoder inside the buffer; no accepted instruction may end past the branch.
    code = image[offset + address - base:offset + address - base + size] + bytes(16)
    if not 5 <= site <= size - 11:
        raise ValueError("case dispatch lies outside the function")
    if site >= 9 and code[site - 9:site - 7] == b"\x0f\x87":
        branch, displacement = site - 9, struct.unpack_from("<i", code, site - 7)[0]
    elif code[site - 5] == 0x77:
        branch, displacement = site - 5, struct.unpack_from("<b", code, site - 4)[0]
    else:
        raise ValueError("case dispatch needs an unsigned bounds branch before the lookup")
    if not 0 <= site - 3 + displacement < size:
        raise ValueError("the default branch leaves the function")
    load, jump = code[site - 1], code[site + 6]
    index, entry = load & 7, load >> 3 & 7
    if (code[site - 3:site - 1] != b"\x0f\xb6" or load >> 6 != 2 or ESP in (index, entry)
            or code[site + 4:site + 6] != b"\xff\x24" or jump != 0x85 | entry << 3):
        raise ValueError("case dispatch needs a byte lookup that feeds the indexed jump")
    if (struct.unpack_from("<I", code, site)[0] != operand
            or struct.unpack_from("<I", code, site + 7)[0] != table):
        raise ValueError("case dispatch operands disagree with the recorded addresses")
    maximum, low = _bounds(code, branch, index)
    selector = table + 4 * entries
    if operand + low != selector:
        raise ValueError("the selector bytes must directly follow the jump table")
    if selector + maximum + 1 > base + length:
        raise ValueError("the selector extends beyond its code section")
    data = image[offset + selector - base:offset + selector - base + maximum + 1]
    if len(data) != maximum + 1:
        raise ValueError("the selector is truncated in the image")
    if max(data) >= entries:
        raise ValueError("the selector names an entry outside the jump table")
    return data


def check_case_dispatches(rebuilt, retail, size, address, link, bindings):
    dispatches, tables = link["case_dispatches"], link.get("tables", {})
    lengths = link.get("selector_lengths", {})
    if type(dispatches) is not dict or not dispatches:
        raise ValueError("case_dispatches maps selector symbols to checked jump tables")
    if type(lengths) is not dict or any(n not in dispatches and n not in link.get("case_selectors", {}) for n in lengths):
        raise ValueError("selector_lengths must give the lengths of checked selector tables")
    others = [link.get(key, {}) for key in
              ("tables", "constants", "writable_strings", "case_selectors", "interior_objects", "vtable_slots")]
    for name, table in dispatches.items():
        if type(table) is not str or table not in tables or any(name in other for other in others):
            raise ValueError("a case dispatch needs a selector of its own and a checked jump table")
        entries = tables[table]
        if type(entries) is not int or not 1 <= entries <= 256:
            raise ValueError("a byte-indexed switch needs between 1 and 256 jump table entries")
        if any(s not in link["symbols"] or s not in bindings for s in (name, table)):
            raise ValueError("a case dispatch needs both addresses of its selector and jump table")
        sites = [field[0] for field in link["fields"] if field[2] == name]
        if (len(sites) != 1 or type(sites[0]) is not int or [sites[0], "abs", name] not in link["fields"]
                or [sites[0] + 7, "abs", table] not in link["fields"]):
            raise ValueError("expected one selector operand followed by its jump table operand")
        original = selector_data(retail, address, size, sites[0], bindings[name]["va"],
                                 bindings[table]["va"], entries)
        if original != selector_data(rebuilt, link["rebuilt_address"], size, sites[0],
                                     link["symbols"][name], link["symbols"][table], entries):
            raise ValueError("the selector bytes differ from retail")
        if name in lengths and (type(lengths[name]) is not int or lengths[name] != len(original)):
            raise ValueError("selector_lengths differs from the bounds compare in retail")
