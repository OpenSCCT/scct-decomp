"""Alignment padding between functions, which is not code and is left out of a target's total.

A target may have pc/padding_maps/<target>.txt. It holds addresses only, never game bytes: one
`start-end` pair of hexadecimal file offsets per line (end exclusive), under a line that names
the image. A run is listed only when all of this holds:

- it is 1 to 15 bytes long and every byte is 0x90, or every byte is 0xcc;
- the byte before it belongs to a function, or to a switch table behind one that the receipt of its
  unit proves (tools/unit_tables.py), and a function starts exactly where it ends;
- it ends on a 16-byte boundary;
- no mapped function, no unit and no such table contains any of it.

Anything else outside a known function stays in the total: multi-byte no-operations, other tables,
alignment inside a function and code that nobody has identified. When a unit comes to cover a
listed byte, that byte counts as code again (see `uncovered`).

Regenerate a map from the retail image:
    python tools/padding_map.py pc/config/TARGET.json IMAGE pc/padding_maps/TARGET.txt FUNCTION_MAP...
"""

import hashlib
import re
import sys
from pathlib import Path

ALIGNMENT = 16
FILL = (0x90, 0xCC)


def find(data, code, functions, units, tables=()):
    """[(start, end)] of the padding in `data`. code, units, tables: [(start, end)]; functions: as function_map.load() returns.

    A table owns its bytes, but no function starts with it."""
    owned, starts = bytearray(len(data)), {start for start, _ in units}
    for entry, spans in functions:
        starts.add(entry)
        for start, end in spans:
            owned[start:end] = b"\1" * (end - start)
    for start, end in [*units, *tables]:
        owned[start:end] = b"\1" * (end - start)
    found = []
    for low, high in code:
        for end in sorted(s for s in starts if low < s < high and s % ALIGNMENT == 0):
            start = end
            while start > low and not owned[start - 1] and data[start - 1] == data[end - 1]:
                start -= 1
            if (0 < end - start < ALIGNMENT and data[end - 1] in FILL and start > low and owned[start - 1]):
                found.append((start, end))
    return found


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
        if not match or not last <= start < end or end - start >= ALIGNMENT or end % ALIGNMENT:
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
    """The padding of a target that has a map, as intervals no unit touches; empty without one."""
    path = Path(folder) / "padding_maps" / f'{target["id"]}.txt'
    return uncovered(load(path, target["image"]["sha256"]), sorted(units)) if path.is_file() else []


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
    result = find(data, [(s["offset"], s["offset"] + s["size"]) for s in target["image"]["executable_sections"] if s["code"]],
                  [f for path in sys.argv[4:] for f in function_map.load(path, target["image"]["sha256"])],
                  [(u["offset"], u["offset"] + u["size"]) for u in target["units"]],
                  [table for u in target["units"] for table in proved_tables(target, u)])
    Path(sys.argv[3]).write_text("# Alignment padding between functions, as file offsets. See tools/padding_map.py.\n"
                                 f"# Image SHA-256 {target['image']['sha256']}\n# start-end (hexadecimal, end exclusive)\n"
                                 + "".join(f"{a:x}-{b:x}\n" for a, b in result), encoding="utf-8", newline="\n")
    print(len(result), "runs,", sum(b - a for a, b in result), "bytes")
