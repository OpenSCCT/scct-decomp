"""Switch tables behind a function that its unit's own verification compares with retail.

The compiler places a switch's jump table, and the byte selector table of a two-level switch, in the
code section right after the function. A unit's "size" often covers the instructions only. The gate
still compares those tables with retail, byte by byte, before it writes a receipt. This module gives
their file intervals, from the committed record alone, so that the reports count them:

- a jump table of an LTCG unit: link_image.check_table compares every entry of each table in
  "ltcg_link": {"tables": {symbol: entries}}, at the address that link_bindings gives the symbol.
- a selector table of an LTCG unit: "ltcg_link": {"selector_lengths": {symbol: bytes}}, directly after
  the jump table that "case_selectors" or "case_dispatches" gives the symbol.
- both tables of a COFF unit with "coff_switch_tail": "coff_switch_lengths": {"table": entries,
  "selector": bytes}, from the first 4-byte boundary after the function.

A recorded length is part of the recipe that the receipt's input digest covers, never of "match".
link_case_selectors.py, link_case_dispatch.py and link_coff_switch_tail.py refuse one that differs
from the number that retail's compare instruction gives. A unit without the field stays valid, and
its selector table stays uncounted.
Other COFF units need nothing: their size is the whole contribution, tables included. The filler between
the instructions and a table is never counted here.

A unit without a receipt proves nothing. A jump table's byte that a unit, the padding map, an assembly
routine or a listed library function already accounts for stays there, and a byte that two jump tables share counts once. A table with
a recorded length must be free of all of these: an overlap means a wrong record and is an error.
"""

from assembly_map import inside, left_out, target_assembly, target_library
from link_image import TABLE_ENTRY_LIMIT
from padding_map import target_padding

SELECTOR_LIMIT = 1024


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


def checked(section, unit, found):
    """The intervals, sorted, when all lie behind the function in its code section."""
    if any(start < section["offset"] or end > section["offset"] + section["size"] for start, end in found):
        raise ValueError(f"{unit['id']}: table outside the unit's code section")
    if any(start < unit["offset"] for start, _ in found):
        raise ValueError(f"{unit['id']}: a table must lie after its function")
    return sorted(found)


def jump_table(unit, symbol, shift):
    start = table_address(unit, symbol) + shift
    entries = number(unit["ltcg_link"]["tables"][symbol], TABLE_ENTRY_LIMIT, f"{unit['id']}: jump table {symbol}")
    return start, start + 4 * entries


def jump_tables(target, unit):
    """[(start, end)] in file offsets, sorted: the jump tables that a linked unit's receipt proves."""
    tables = unit.get("ltcg_link", {}).get("tables", {})
    if "match" not in unit or not tables:
        return []
    section = code_section(target, unit)
    shift = section["offset"] - section["address"]
    return checked(section, unit, [jump_table(unit, symbol, shift) for symbol in tables])


def measured_tables(target, unit):
    """[(start, end)] in file offsets, sorted: the tables that the receipt proves by a recorded length."""
    link = unit.get("ltcg_link", {})
    if "match" not in unit or "selector_lengths" not in link and "coff_switch_lengths" not in unit:
        return []
    section = code_section(target, unit)
    shift, found = section["offset"] - section["address"], []
    if "coff_switch_lengths" in unit:
        lengths = unit["coff_switch_lengths"]
        if ("coff_switch_tail" not in unit or "ltcg_link" in unit or type(lengths) is not dict
                or set(lengths) != {"table", "selector"}):
            raise ValueError(f"{unit['id']}: coff_switch_lengths belongs to a checked COFF switch tail")
        start = ((unit["offset"] - shift + unit["size"] + 3) & ~3) + shift
        end = start + 4 * number(lengths["table"], 256, f"{unit['id']}: jump table")
        found = [(start, end), (end, end + number(lengths["selector"], SELECTOR_LIMIT, f"{unit['id']}: selector table"))]
        return checked(section, unit, found)
    lengths = link["selector_lengths"]
    if type(lengths) is not dict:
        raise ValueError(f"{unit['id']}: selector_lengths maps selector symbols to byte counts")
    for symbol, length in lengths.items():
        number(length, SELECTOR_LIMIT, f"{unit['id']}: selector table {symbol}")
        owners = [link[key][symbol] for key in ("case_selectors", "case_dispatches") if symbol in link.get(key, {})]
        if len(owners) != 1 or owners[0] not in link.get("tables", {}):
            raise ValueError(f"{unit['id']}: selector table {symbol} has no proved jump table")
        _, start = jump_table(unit, owners[0], shift)
        # A dispatch may bind a lower address (link_case_dispatch.py), which its own check resolves.
        if symbol in link.get("case_selectors", {}) and table_address(unit, symbol) + shift != start:
            raise ValueError(f"{unit['id']}: selector table {symbol} must directly follow its jump table")
        found.append((start, start + length))
    return checked(section, unit, found)


def proved_tables(target, unit):
    """[(start, end)] in file offsets, sorted: every table behind the unit's code that its receipt proves."""
    return sorted(jump_tables(target, unit) + measured_tables(target, unit))


def overlap(interval, others):
    return next((o for o in others if o[0] < interval[1] and interval[0] < o[1]), None)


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

    A verified unit's jump tables come first, so a candidate never takes a byte from it."""
    spans = [(u["offset"], u["offset"] + u["size"]) for u in target["units"]]
    padding = target_padding(folder, target, spans)
    assembly, library = target_assembly(folder, target), target_library(folder, target)
    outside = left_out(assembly, library)
    units = sorted((u for u in target["units"] if not inside(u, outside)), key=lambda u: u.get("recipe_evidence") is None)
    jumps = {u["id"]: jump_tables(target, u) for u in units}
    measured = {u["id"]: measured_tables(target, u) for u in units}
    groups = [("a unit", spans), ("padding", padding), ("an assembly routine", assembly),
              ("a library function", library),
              ("a jump table", [t for tables in jumps.values() for t in tables])]
    taken, result = [*spans, *padding, *outside], {}
    for identifier, tables in measured.items():
        for table in tables:
            for what, others in groups:
                hit = overlap(table, others)
                if hit:
                    raise ValueError(f"{identifier}: the table at {table[0]:#x}-{table[1]:#x} runs into {what} "
                                     f"at {hit[0]:#x}-{hit[1]:#x}")
        if tables:
            result[identifier] = list(tables)
            groups.append(("another table", tables))
        if any(a[1] > b[0] for a, b in zip(tables, tables[1:])):
            raise ValueError(f"{identifier}: its tables overlap")
    taken += [t for tables in result.values() for t in tables]
    for unit in units:
        for interval in jumps[unit["id"]]:
            parts = without(interval, taken)
            if parts:
                result.setdefault(unit["id"], []).extend(parts)
                taken += parts
    return result


def table_bytes(tables, unit):
    return sum(end - start for start, end in tables.get(unit["id"], ()))
