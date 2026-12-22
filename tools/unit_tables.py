"""Switch tables behind a function that its unit's own verification compares with retail.

The compiler places a switch's jump table, and the byte selector table of a two-level switch, in the
code section right after the function. A unit's "size" often covers the instructions only. The gate
still compares those tables with retail, entry by entry, before it writes a receipt. This module gives
their file intervals, from the committed record alone, so that the reports count them:

- a jump table of an LTCG unit: link_image.check_table compares every entry of each table in
  "ltcg_link": {"tables": {symbol: entries}}, at the address that link_bindings gives the symbol.

Selector tables are not counted. Only the compare instruction gives their number, and no record holds it.
Other COFF units need nothing: their size is the whole contribution, tables included. The filler between
the instructions and a table is never counted here.

A unit without a receipt proves nothing. A byte that a unit, the padding map or an assembly routine
already accounts for stays there, and a byte that two tables share counts once.
"""

from assembly_map import inside, target_assembly
from link_image import TABLE_ENTRY_LIMIT
from padding_map import target_padding


def code_section(target, unit):
    for section in target["image"]["executable_sections"]:
        if (section["code"] and section["offset"] <= unit["offset"]
                and unit["offset"] + unit["size"] <= section["offset"] + section["size"]):
            return section
    raise ValueError(f"{unit['id']}: unit outside a measured code section")


def number(value, limit, what):
    if type(value) is not int or not 1 <= value <= limit:
        raise ValueError(f"{what} needs a count between 1 and {limit}")
    return value


def table_address(unit, symbol):
    binding = unit.get("link_bindings", {}).get(symbol)
    if not isinstance(binding, dict) or type(binding.get("va")) is not int:
        raise ValueError(f"{unit['id']}: missing link address for table {symbol}")
    return binding["va"]


def proved_tables(target, unit):
    """[(start, end)] in file offsets, sorted: the tables outside its size that the unit's receipt proves."""
    tables = unit.get("ltcg_link", {}).get("tables", {})
    if "match" not in unit or not tables:
        return []
    section = code_section(target, unit)
    shift, found = section["offset"] - section["address"], []
    for symbol, entries in tables.items():
        start = table_address(unit, symbol) + shift
        found.append((start, start + 4 * number(entries, TABLE_ENTRY_LIMIT, f"{unit['id']}: jump table {symbol}")))
    if any(start < section["offset"] or end > section["offset"] + section["size"] for start, end in found):
        raise ValueError(f"{unit['id']}: table outside the unit's code section")
    if any(start < unit["offset"] for start, _ in found):
        raise ValueError(f"{unit['id']}: a table must lie after its function")
    return sorted(found)


def without(interval, taken):
    """The parts of an interval that no interval in `taken` touches."""
    start, end = interval
    parts = []
    for low, high in sorted(t for t in taken if t[0] < end and start < t[1]):
        if start < low:
            parts.append((start, low))
        start = max(start, high)
    if start < end:
        parts.append((start, end))
    return parts


def target_tables(folder, target):
    """{unit id: [(start, end)]}: the table bytes to add to each unit's size, no byte twice.

    A verified unit's tables come first, so a candidate never takes a byte from it."""
    units = target["units"]
    taken = [(u["offset"], u["offset"] + u["size"]) for u in units]
    padding, assembly = target_padding(folder, target, taken), target_assembly(folder, target)
    taken += padding + assembly
    result = {}
    for unit in sorted(units, key=lambda u: u.get("recipe_evidence") is None):
        if inside(unit, assembly):
            continue
        for interval in proved_tables(target, unit):
            parts = without(interval, taken)
            if parts:
                result.setdefault(unit["id"], []).extend(parts)
                taken += parts
    return result


def table_bytes(tables, unit):
    return sum(end - start for start, end in tables.get(unit["id"], ()))
