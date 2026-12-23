"""Functions that a target's total leaves out: assembly routines, and library functions nobody here can build.

A target may have pc/assembly_maps/<target>.tsv. It names the image on its first line. Each further
line is one routine, with three tab-separated fields:

- its intervals, `start-end` in hexadecimal file offsets (end exclusive), separated by commas;
- its name, or `-` when no evidence names it;
- the evidence that the original was assembly.

A routine belongs here only when the evidence shows that its whole body was assembly. That it is hard
to match, or that no compiler at hand produces it, is not evidence. A function that mixes C++ statements
with assembly stays in the total, unless the project owner put it on the list (AGENTS.md, "Ruling, 2026-12-23:
assembly in a thin C++ shell"). The file holds addresses and short descriptions, never game bytes.

A target may also have pc/library_maps/<target>.tsv, in the same format. It lists functions that came ready-made
in a static library and that only a compiler without a clean copy at hand can build. They were not written in
assembly, so they have a list and a report field of their own. The project owner decides what goes on it
(AGENTS.md, "Ruling, 2026-12-23: D3DX8 functions built with Intel C++"). tools/evidence/libsections.c checks its rows against the library itself.

A counted unit takes its bytes back from either list, so nothing is both counted and left out.
"""

import re
from pathlib import Path

from padding_map import uncovered


def load(path, image_sha256):
    """[(start, end, name, evidence)], one entry per interval, sorted."""
    lines = Path(path).read_text(encoding="utf-8").splitlines()
    if f"# Image SHA-256 {image_sha256}" not in lines:
        raise ValueError(f"{path}: map belongs to another image")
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


def _uncounted(folder, target, maps):
    """The intervals of a target's map in the folder `maps` that no counted unit touches; empty without a map."""
    path = Path(folder) / maps / f'{target["id"]}.tsv'
    if not path.is_file():
        return []
    counted = sorted((u["offset"], u["offset"] + u["size"]) for u in target["units"]
                     if "match" in u and u.get("recipe_evidence") is not None)
    return uncovered([entry[:2] for entry in load(path, target["image"]["sha256"])], counted)


def target_assembly(folder, target):
    """The intervals of a target's assembly routines that no counted unit touches."""
    return _uncounted(folder, target, "assembly_maps")


def target_library(folder, target):
    """The intervals of a target's left-out library functions that no counted unit touches."""
    return _uncounted(folder, target, "library_maps")


def left_out(assembly, library):
    """Both lists as one, sorted. A byte on both would leave the total twice, so that is an error."""
    found = sorted([*assembly, *library])
    if any(a[1] > b[0] for a, b in zip(found, found[1:])):
        raise ValueError("a function is on the assembly map and on the library map")
    return found


def inside(unit, intervals):
    """Whether a unit touches one of the intervals."""
    return any(start < unit["offset"] + unit["size"] and unit["offset"] < end for start, end in intervals)
