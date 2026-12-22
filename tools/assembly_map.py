"""Routines that were written in assembly, which a target's total leaves out.

A target may have pc/assembly_maps/<target>.tsv. It names the image on its first line. Each further
line is one routine, with three tab-separated fields:

- its intervals, `start-end` in hexadecimal file offsets (end exclusive), separated by commas;
- its name, or `-` when no evidence names it;
- the evidence that the original was assembly.

A routine belongs here only when the evidence shows that its whole body was assembly. That it is hard
to match, or that no compiler at hand produces it, is not evidence. A function that mixes C++ statements
with assembly stays in the total. The file holds addresses and short descriptions, never game bytes.

A counted unit takes its bytes back (see `target_assembly`), so nothing is both counted and left out.
"""

import re
from pathlib import Path

from padding_map import uncovered


def load(path, image_sha256):
    """[(start, end, name, evidence)], one entry per interval, sorted."""
    lines = Path(path).read_text(encoding="utf-8").splitlines()
    if f"# Image SHA-256 {image_sha256}" not in lines:
        raise ValueError(f"{path}: assembly map belongs to another image")
    found = []
    for number, text in enumerate(lines, 1):
        if not text.strip() or text.startswith("#"):
            continue
        fields = text.split("\t")
        if len(fields) != 3 or not all(field.strip() for field in fields):
            raise ValueError(f"{path}:{number}: a routine needs its intervals, a name and evidence")
        for interval in fields[0].split(","):
            match = re.fullmatch(r"([0-9a-f]+)-([0-9a-f]+)", interval)
            if not match or int(match[1], 16) >= int(match[2], 16):
                raise ValueError(f"{path}:{number}: invalid interval {interval!r}")
            found.append((int(match[1], 16), int(match[2], 16), fields[1], fields[2]))
    found.sort()
    if any(a[1] > b[0] for a, b in zip(found, found[1:])):
        raise ValueError(f"{path}: overlapping routines")
    return found


def target_assembly(folder, target):
    """The intervals of a target's assembly routines that no counted unit touches; empty without a map."""
    path = Path(folder) / "assembly_maps" / f'{target["id"]}.tsv'
    if not path.is_file():
        return []
    counted = sorted((u["offset"], u["offset"] + u["size"]) for u in target["units"]
                     if "match" in u and u.get("recipe_evidence") is not None)
    return uncovered([entry[:2] for entry in load(path, target["image"]["sha256"])], counted)


def inside(unit, intervals):
    """Whether a unit touches one of the intervals."""
    return any(start < unit["offset"] + unit["size"] and unit["offset"] < end for start, end in intervals)
