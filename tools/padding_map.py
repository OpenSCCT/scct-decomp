"""Alignment padding between functions, which is not code and is left out of a target's total.

A target may have pc/padding_maps/<target>.txt. It holds addresses only, never game bytes: one
`start-end` pair of hexadecimal file offsets per line (end exclusive), under a line that names
the image. A line of the kinds 4 and 5 ends in the word `routine` or `object`. There are five kinds of run:

1. Fill bytes in front of a function. All bytes are 0x90 or all bytes are 0xcc.
2. No-operations in front of a function. The run is exactly a sequence of the encodings in NOPS.
3. No-operations in front of a switch table that the receipt of its unit proves (tools/unit_tables.py).
   The compiler puts a table on a 4-byte boundary, behind the last instruction of its function.
4. `routine`: 16 to 47 bytes between two routines of pc/assembly_maps/ or pc/library_maps/.
5. `object`: 1 to 3 bytes of 0xcc in front of an object that the linker puts on a 2-byte or 4-byte boundary.

The kinds 1, 2 and 3 obey these rules:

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

The kinds 4 and 5 are narrow exceptions (AGENTS.md, "Decision, 2026-12-23: the last padding"). For both, the
code before the run must stop, as above. Nothing in the image may lead into the run either. For addresses, calls and
near jumps that test reads every byte position, not only decoded instructions. For short jumps it reads the decoded
instructions of the functions within reach. Where code cannot be decoded, it reads every byte position. A chance hit
keeps a run in the total.

A `routine` run also obeys these rules:

- one listed routine ends where it starts;
- another one starts where it ends, on a 32-byte boundary;
- it is a sequence of the encodings in NOPS;
- a run of 0xcc may follow them only when the routine behind it opens an object section with a known alignment
  (SECTION_ALIGNMENT). The no-operations must then end on a 16-byte boundary. The 0xcc bytes must be fewer than
  that alignment.

An `object` run obeys these rules:

- all bytes are 0xcc;
- they are fewer than the alignment of what follows;
- behind it starts either a unit with an `import_thunk` record or a routine of the assembly map that SECTION_ALIGNMENT
  names. The linker puts the first kind on a 2-byte boundary (pc/evidence/versus-last-padding.md).

Two forms of filler that look alike are treated apart:

- `add eax, 0` (05 00000000) changes the flags. It is no real no-operation. Microsoft's listing.inc
  documents it as the 5-byte filler of its npad macro. It counts only as a whole run or behind the 7-byte
  filler in a 12-byte run.
- A no-operation in front of a loop is inside its function. The function executes it. It is code.

Anything else outside a known function stays in the total: other longer runs, other tables, alignment inside a
function and code that nobody has identified. When a unit comes to cover a listed byte, that byte counts
as code again (see `uncovered`). A run in front of a table counts as code again when no receipt proves
the table any more. The same holds for a run of the kinds 4 and 5 when its neighbour is gone (see `target_padding`).

Regenerate a map from the retail image (needs Capstone, see pc/README.md):
    python tools/padding_map.py pc/config/TARGET.json IMAGE pc/padding_maps/TARGET.txt FUNCTION_MAP...
"""

import hashlib
import re
import struct
import sys
from pathlib import Path

ALIGNMENT = 16
TABLE_ALIGNMENT = 4
ROUTINE_ALIGNMENT = 32
ROUTINE_LIMIT = 48
IMPORT_ALIGNMENT = 2
# The alignment that the header of a library object's code section states, by the name of the routine that opens the
# section. pc/evidence/versus-last-padding.md names the libraries.
SECTION_ALIGNMENT = {"_a_atan": 64, "__EH_prolog": 4}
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


def finished(data, begin, end, starts, decode=instructions):
    """Whether the function from begin to end stops there and does not go on behind `end`. starts: function starts."""
    listing, at = decode(data, begin, end), begin
    for instruction in listing or ():
        at += len(instruction)
        target = jump_target(instruction, at)
        if target is not None and target >= end and target not in starts:
            return False
    return bool(listing) and stops(listing[-1])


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

    def is_filler(start, end):
        """Whether the run is made of no-operations that nothing runs into."""
        return (is_nop_run(data[start:end]) and not data.startswith(NOPS[1:], end)
                and (start in table_ends or start in bodies and all(finished(data, begin, start, starts, decode) for begin in bodies[start])))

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


def is_routine_run(body, alignment=0):
    """Whether the bytes can stand between two listed routines. alignment: of the object section behind them, if known."""
    fill = len(body) - len(body.rstrip(b"\xcc"))
    return (ALIGNMENT <= len(body) < ROUTINE_LIMIT and bool(NOP_RUN.fullmatch(body[:len(body) - fill]))
            and (not fill or fill < alignment and fill % ALIGNMENT == 0))


def is_object_run(body, alignment):
    """Whether the bytes can be linker fill in front of an object with this alignment."""
    return alignment in (2, 4) and 0 < len(body) < alignment and body == b"\xcc" * len(body)


NEAR_JUMP = re.compile(rb"(?=(?:[\xe8\xe9]|\x0f[\x80-\x8f])([\s\S]{4}))")


def near_targets(data, code):
    """Every offset that a near jump or call would lead to if one stood at any byte position of the code."""
    found = set()
    for low, high in code:
        for match in NEAR_JUMP.finditer(data, low, high):
            found.add(match.end(1) + struct.unpack("<i", match[1])[0])
    return found


def entered(data, start, end, origin, near, bodies, decode=instructions):
    """Whether anything may lead into the run. origin: the address of offset 0; near: from near_targets().

    bodies: [(start, end)] of the known functions. Only those within the 128 bytes of a short jump count."""
    if any(at in near for at in range(start, end)):
        return True
    if any(struct.pack("<I", origin + at) in data for at in range(start, end)):
        return True
    low, high = max(0, start - 129), min(len(data) - 1, end + 126)
    decoded, places = set(), set()                             # places: where a short jump may stand
    for begin, stop in bodies:
        if begin < high and low < stop:
            listing, at = decode(data, begin, stop), begin
            if listing:
                decoded.update(range(begin, stop))
                for instruction in listing:
                    if low <= at < high:
                        places.add(at)
                    at += len(instruction)
    unknown = {*range(low, start), *range(end, high)} - decoded
    for at in places | unknown:
        target = jump_target(data[at:at + 2], at + 2) if data[at] not in (0xE9, 0x0F) else None
        if target is not None and start <= target < end:
            return True
    return False


def find_exceptions(data, code, functions, units, tables, listed, aligned, origin=0, decode=instructions):
    """[(start, end, word)] of the kinds 4 and 5. code, functions, units, tables, decode: as for find().

    listed: [(start, end)] of the routines on the assembly and library maps; aligned: {start: alignment} of the objects
    whose alignment is known; origin: the address of offset 0."""
    starts, bodies = {start for start, _ in (*units, *listed)} | {entry for entry, _ in functions}, {}
    for start, end in [*(span for _, spans in functions for span in spans), *units, *listed]:
        bodies.setdefault(end, set()).add(start)
    owned = bytearray(len(data))
    for start, end in [*((min(begins), end) for end, begins in bodies.items()), *tables]:
        owned[start:end] = b"\1" * (end - start)
    listed_starts, listed_ends = {start for start, _ in listed}, {end for _, end in listed}
    candidates = []
    for low, high in code:
        for end in sorted(listed_starts | set(aligned)):
            start = end
            while start > low and not owned[start - 1] and end - start < ROUTINE_LIMIT:
                start -= 1
            if not low < start < end < high or start not in bodies:
                continue
            run = data[start:end]
            if end % ALIGNMENT == 0 and end - start < ALIGNMENT:
                continue                                        # the kinds 1 and 2 decide about it
            if (start in listed_ends and end in listed_starts and end % ROUTINE_ALIGNMENT == 0
                    and is_routine_run(run, aligned.get(end, 0)) and not data.startswith(NOPS, end)):
                candidates.append((start, end, "routine"))
            elif end % aligned.get(end, 1) == 0 and is_object_run(run, aligned.get(end, 0)):
                candidates.append((start, end, "object"))
    spans = [(begin, end) for end, begins in bodies.items() for begin in begins]
    near = near_targets(data, code) if candidates else ()
    return [(start, end, word) for start, end, word in candidates
            if all(finished(data, begin, start, starts, decode) for begin in bodies[start])
            and not entered(data, start, end, origin, near, spans, decode)]


def neighbours(folder, target):
    """The two arguments `listed` and `aligned` of find_exceptions(), from a target's maps and its proved units."""
    import assembly_map   # assembly_map imports this module
    listed, aligned = [], {}
    for kind in ("assembly_maps", "library_maps"):
        path = Path(folder) / kind / f'{target["id"]}.tsv'
        for start, end, name, _ in assembly_map.load(path, target["image"]["sha256"]) if path.is_file() else ():
            listed.append((start, end))
            if kind == "assembly_maps" and name in SECTION_ALIGNMENT:
                aligned[start] = SECTION_ALIGNMENT[name]
    for unit in target["units"]:
        if "import_thunk" in unit and "match" in unit:
            aligned[unit["offset"]] = IMPORT_ALIGNMENT
    return sorted(listed), aligned


def load(path, image_sha256):
    """[(start, end, word)] from a padding map file. The word is empty for the kinds 1 to 3."""
    lines = Path(path).read_text(encoding="utf-8").splitlines()
    if f"# Image SHA-256 {image_sha256}" not in lines:
        raise ValueError(f"{path}: padding map belongs to another image")
    ranges, last = [], 0
    for number, text in enumerate(lines, 1):
        if not text.strip() or text.startswith("#"):
            continue
        match = re.fullmatch(r"([0-9a-f]+)-([0-9a-f]+)( routine| object)?", text)
        start, end, word = (int(match[1], 16), int(match[2], 16), (match[3] or "").strip()) if match else (0, 0, "")
        shortest = 1
        if word == "routine":
            shortest, limit, alignment = ALIGNMENT, ROUTINE_LIMIT, ROUTINE_ALIGNMENT
        elif word == "object":
            limit = alignment = 2 if end % 4 else 4
        else:
            # Only a run in front of a table may end on a smaller boundary (see target_padding).
            limit = alignment = TABLE_ALIGNMENT if end % ALIGNMENT else ALIGNMENT
        if not match or not last <= start < end or not shortest <= end - start < limit or end % alignment:
            raise ValueError(f"{path}:{number}: invalid padding interval {text!r}")
        ranges.append((start, end, word))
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

    A run in front of a switch table needs the receipt that proves the table. A `routine` run needs both of its
    routines on the maps. An `object` run needs its proved import jump or its routine."""
    path = Path(folder) / "padding_maps" / f'{target["id"]}.txt'
    if not path.is_file():
        return []
    rows = load(path, target["image"]["sha256"])
    words = {(start, end): word for start, end, word in rows}
    padding = uncovered([(start, end) for start, end, _ in rows], sorted(units))
    listed, aligned = neighbours(folder, target) if any(words.values()) else ([], {})
    starts, ends, tables = {start for start, _ in listed}, {end for _, end in listed}, set()
    if any(end % ALIGNMENT and not words[start, end] for start, end in padding):
        from unit_tables import proved_tables   # unit_tables imports this module
        tables = {start for unit in target["units"] for start, _ in proved_tables(target, unit)}

    def proved(start, end):
        if words[start, end] == "routine":
            return start in ends and end in starts
        if words[start, end] == "object":
            return end - start < aligned.get(end, 0)
        return end % ALIGNMENT == 0 or end in tables
    return [run for run in padding if proved(*run)]


if __name__ == "__main__":
    if len(sys.argv) < 5:
        sys.exit(__doc__)
    import function_map
    from manifests import load_target
    from unit_tables import proved_tables
    target = load_target(Path(sys.argv[1]))
    data = Path(sys.argv[2]).read_bytes()
    if hashlib.sha256(data).hexdigest() != target["image"]["sha256"]:
        sys.exit("this is not the target's locked image")
    sections = [s for s in target["image"]["executable_sections"] if s["code"]]
    if len({s["address"] - s["offset"] for s in sections}) != 1:
        sys.exit("expected code sections with one distance between offset and address")
    code = [(s["offset"], s["offset"] + s["size"]) for s in sections]
    functions = [f for path in sys.argv[4:] for f in function_map.load(path, target["image"]["sha256"])]
    units = [(u["offset"], u["offset"] + u["size"]) for u in target["units"]]
    tables = [table for u in target["units"] for table in proved_tables(target, u)]
    listed, aligned = neighbours(Path(sys.argv[1]).parent.parent, target)
    # The total leaves the listed routines out by their own maps.
    result = [(a, b, "") for a, b in uncovered(find(data, code, functions, units, tables), listed)]
    result += find_exceptions(data, code, functions, units, tables, listed, aligned,
                              sections[0]["address"] - sections[0]["offset"])
    result.sort()
    Path(sys.argv[3]).write_text("# Alignment padding between functions and in front of switch tables, as file offsets. See tools/padding_map.py.\n"
                                 f"# Image SHA-256 {target['image']['sha256']}\n# start-end (hexadecimal, end exclusive)\n"
                                 + "".join(f"{a:x}-{b:x} {word}".rstrip() + "\n" for a, b, word in result), encoding="utf-8", newline="\n")
    print(len(result), "runs,", sum(b - a for a, b, _ in result), "bytes")
