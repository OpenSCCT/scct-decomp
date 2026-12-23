"""Alignment padding between functions, which is not code and is left out of a target's total.

A target may have pc/padding_maps/<target>.txt. It holds addresses only, never game bytes: one
`start-end` pair of hexadecimal file offsets per line (end exclusive), under a line that names
the image. There are three kinds of run:

1. Fill bytes in front of a function. All bytes are 0x90 or all bytes are 0xcc.
2. No-operations in front of a function. The run is exactly a sequence of the encodings in NOPS.
3. No-operations in front of a switch table that the receipt of its unit proves (tools/unit_tables.py).
   The compiler puts a table on a 4-byte boundary, behind the last instruction of its function.

Every run obeys these rules:

- it ends on the boundary (16 bytes for a function, 4 for a table) and is shorter than that boundary;
- the function or the table starts exactly where the run ends;
- the byte before it belongs to a function or to a proved switch table;
- no mapped function, no unit and no proved table contains any of it;
- no routine in pc/assembly_maps/ or pc/library_maps/ contains any of it. No byte leaves the total twice.

A run of the kinds 2 and 3 needs one proof more, because its bytes are instructions. The code before it
must never run into it. Either a proved table ends there, or the disassembly of the function shows both:

- its last instruction is a jmp, a ret or an int3;
- none of its jumps leads to the run or past it, except to the start of another function. Such a jump
  means that the function goes on behind the run.

A run without this proof stays in the total. That includes a run behind a call, even when the call never
returns. So does a run that goes on behind the start of a mapped function, because that start is wrong.

Two forms of filler that look alike are treated apart:

- `add eax, 0` (05 00000000) changes the flags. It is no real no-operation. Microsoft's listing.inc
  documents it as the 5-byte filler of its npad macro. It counts only as a whole run or behind the 7-byte
  filler in a 12-byte run.
- A no-operation in front of a loop is inside its function. The function executes it. It is code.

Anything else outside a known function stays in the total: longer runs, other tables, alignment inside a
function and code that nobody has identified. When a unit comes to cover a listed byte, that byte counts
as code again (see `uncovered`). A run in front of a table counts as code again when no receipt proves
the table any more (see `target_padding`).

Regenerate a map from the retail image (needs Capstone, see pc/README.md):
    python tools/padding_map.py pc/config/TARGET.json IMAGE pc/padding_maps/TARGET.txt FUNCTION_MAP...
"""

import hashlib
import re
import sys
from pathlib import Path

ALIGNMENT = 16
TABLE_ALIGNMENT = 4
FILL = (0x90, 0xCC)
# Each leaves every register and flag alone. No encoding is the start of another one.
NOPS = tuple(bytes.fromhex(text) for text in (
    "90",               # nop
    "8bff",             # mov edi, edi
    "8bf6",             # mov esi, esi
    "8d4900",           # lea ecx, [ecx+0]
    "8d7600",           # lea esi, [esi+0]
    "8d642400",         # lea esp, [esp+0]
    "8d742600",         # lea esi, [esi+0] with a SIB byte
    "8d9b00000000",     # lea ebx, [ebx+0]
    "8db600000000",     # lea esi, [esi+0]
    "8dbf00000000",     # lea edi, [edi+0]
    "8da42400000000",   # lea esp, [esp+0]
    "8db42600000000",   # lea esi, [esi+0] with a SIB byte
    "8dbc2700000000",   # lea edi, [edi+0] with a SIB byte
))
NOP_RUN = re.compile(b"(?:" + b"|".join(map(re.escape, NOPS)) + b")+")
ADD_EAX_RUNS = (bytes.fromhex("0500000000"), bytes.fromhex("8da424000000000500000000"))


def is_nop_run(body):
    """Whether the bytes are exactly a sequence of filler instructions."""
    return bool(NOP_RUN.fullmatch(body)) or body in ADD_EAX_RUNS


def instructions(data, start, end):
    """The bytes of each instruction from start to end, or None when they do not end exactly there."""
    from capstone import CS_ARCH_X86, CS_MODE_32, Cs
    found = [bytes(i.bytes) for i in Cs(CS_ARCH_X86, CS_MODE_32).disasm(data[start:end], start)]
    return found if sum(map(len, found)) == end - start else None


def stops(instruction):
    """Whether execution never continues behind this instruction: a jmp, a ret or an int3."""
    if instruction[0] == 0xFF:
        return instruction[1] >> 3 & 7 in (4, 5)
    return instruction[0] in (0xC2, 0xC3, 0xCC, 0xE9, 0xEB)


def jump_target(instruction, end):
    """Where a direct jump leads that ends at `end`, or None for any other instruction."""
    first = instruction[0]
    if first == 0xEB or 0x70 <= first <= 0x7F or 0xE0 <= first <= 0xE3:
        width = 1
    elif first == 0xE9 or first == 0x0F and 0x80 <= instruction[1] <= 0x8F:
        width = 4
    else:
        return None
    return end + int.from_bytes(instruction[-width:], "little", signed=True)


def find(data, code, functions, units, tables=(), decode=instructions):
    """[(start, end)] of the padding in `data`. code, units, tables: [(start, end)]; functions: as function_map.load() returns.

    A table owns its bytes, but no function starts with it. decode: as `instructions`."""
    owned, starts, bodies = bytearray(len(data)), {start for start, _ in units}, {}
    for entry, spans in functions:
        starts.add(entry)
    for start, end in [*(span for _, spans in functions for span in spans), *units]:
        owned[start:end] = b"\1" * (end - start)
        bodies.setdefault(end, set()).add(start)
    for start, end in tables:
        owned[start:end] = b"\1" * (end - start)
    table_starts, table_ends = {start for start, _ in tables}, {end for _, end in tables}

    def finished(begin, end):
        """Whether the function from begin to end stops there and does not go on behind `end`."""
        listing, at = decode(data, begin, end), begin
        for instruction in listing or ():
            at += len(instruction)
            target = jump_target(instruction, at)
            if target is not None and target >= end and target not in starts:
                return False
        return bool(listing) and stops(listing[-1])

    def is_filler(start, end):
        """Whether the run is made of no-operations that nothing runs into."""
        return (is_nop_run(data[start:end]) and not data.startswith(NOPS[1:], end)
                and (start in table_ends or start in bodies and all(finished(begin, start) for begin in bodies[start])))

    found = set()
    for low, high in code:
        for boundaries, alignment in ((starts, ALIGNMENT), (table_starts, TABLE_ALIGNMENT)):
            for end in boundaries:
                if not low < end < high or end % alignment:
                    continue
                start = end
                while start > low and not owned[start - 1] and end - start < alignment:
                    start -= 1
                if not 0 < end - start < alignment or start == low or not owned[start - 1]:
                    continue
                run = data[start:end]
                if (boundaries is starts and run[0] in FILL and run == run[:1] * len(run)
                        or is_filler(start, end)):
                    found.add((start, end))
    return sorted(found)


def load(path, image_sha256):
    """[(start, end)] from a padding map file."""
    lines = Path(path).read_text(encoding="utf-8").splitlines()
    if f"# Image SHA-256 {image_sha256}" not in lines:
        raise ValueError(f"{path}: padding map belongs to another image")
    ranges, last = [], 0
    for number, text in enumerate(lines, 1):
        if not text.strip() or text.startswith("#"):
            continue
        match = re.fullmatch(r"([0-9a-f]+)-([0-9a-f]+)", text)
        start, end = (int(match[1], 16), int(match[2], 16)) if match else (0, 0)
        # Only a run in front of a table may end on a smaller boundary (see target_padding).
        alignment = TABLE_ALIGNMENT if end % ALIGNMENT else ALIGNMENT
        if not match or not last <= start < end or end - start >= alignment or end % alignment:
            raise ValueError(f"{path}:{number}: invalid padding interval {text!r}")
        ranges.append((start, end))
        last = end
    return ranges


def uncovered(padding, units):
    """The padding intervals that no unit touches. Both lists are sorted and free of overlaps."""
    kept, at = [], 0
    for start, end in padding:
        while at < len(units) and units[at][1] <= start:
            at += 1
        if at == len(units) or units[at][0] >= end:
            kept.append((start, end))
    return kept


def target_padding(folder, target, units):
    """The padding of a target that has a map, as intervals no unit touches; empty without one.

    A run that ends on a 4-byte boundary only is left out unless a proved switch table starts there."""
    path = Path(folder) / "padding_maps" / f'{target["id"]}.txt'
    if not path.is_file():
        return []
    padding = uncovered(load(path, target["image"]["sha256"]), sorted(units))
    if all(end % ALIGNMENT == 0 for _, end in padding):
        return padding
    from unit_tables import proved_tables   # unit_tables imports this module
    tables = {start for unit in target["units"] for start, _ in proved_tables(target, unit)}
    return [(start, end) for start, end in padding if end % ALIGNMENT == 0 or end in tables]


if __name__ == "__main__":
    if len(sys.argv) < 5:
        sys.exit(__doc__)
    import assembly_map
    import function_map
    from manifests import load_target
    from unit_tables import proved_tables
    target = load_target(Path(sys.argv[1]))
    data = Path(sys.argv[2]).read_bytes()
    if hashlib.sha256(data).hexdigest() != target["image"]["sha256"]:
        sys.exit("this is not the target's locked image")
    result = find(data, [(s["offset"], s["offset"] + s["size"]) for s in target["image"]["executable_sections"] if s["code"]],
                  [f for path in sys.argv[4:] for f in function_map.load(path, target["image"]["sha256"])],
                  [(u["offset"], u["offset"] + u["size"]) for u in target["units"]],
                  [table for u in target["units"] for table in proved_tables(target, u)])
    # The total leaves these routines out by their own maps.
    maps = [Path(sys.argv[1]).parent.parent / kind / f'{target["id"]}.tsv' for kind in ("assembly_maps", "library_maps")]
    listed = [entry[:2] for path in maps if path.is_file() for entry in assembly_map.load(path, target["image"]["sha256"])]
    result = uncovered(result, sorted(listed))
    Path(sys.argv[3]).write_text("# Alignment padding between functions and in front of switch tables, as file offsets. See tools/padding_map.py.\n"
                                 f"# Image SHA-256 {target['image']['sha256']}\n# start-end (hexadecimal, end exclusive)\n"
                                 + "".join(f"{a:x}-{b:x}\n" for a, b in result), encoding="utf-8", newline="\n")
    print(len(result), "runs,", sum(b - a for a, b in result), "bytes")
