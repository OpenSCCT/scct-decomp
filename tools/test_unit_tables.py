"""Switch tables count with the unit whose receipt proves them, once, and never by a guessed number."""

from pathlib import Path
import tempfile
import unittest

import unit_tables
from bytematch import build_report
from progress import inputs_digest, summary
from test_progress import pe, target

BASE = 4096 - 0x400     # the fixture's .text: 100 bytes at file offset 0x400, address 0x1000
EVIDENCE = dict(recipe_evidence=dict(compiler="synthetic", flags=["/O2"], basis="basis.md"))


def switch(offset, size, tables, name="f", **more):
    """A linked unit; tables: {symbol: (file offset, entries)}."""
    return dict(id=name, offset=offset, size=size, rebuilt_offset=0, inputs=["src/f.c"], toolchain="synthetic",
                build_command="synthetic /O2", match={},
                link_bindings={s: dict(va=at + BASE, basis="synthetic") for s, (at, _) in tables.items()},
                ltcg_link=dict(tables={s: n for s, (_, n) in tables.items()}), **more)


def selector(offset, size, at, entries, length, name="f", key="case_selectors", **more):
    """A linked two-level switch: its jump table at `at`, then `length` selector bytes."""
    unit = switch(offset, size, {"$a": (at, entries)}, name=name, **more)
    unit["link_bindings"]["$s"] = dict(va=at + 4 * entries + BASE, basis="synthetic")
    unit["ltcg_link"].update({key: {"$s": "$a"}, "selector_lengths": {"$s": length}})
    return unit


def coff(offset, size, entries=None, length=None, name="f", **more):
    unit = dict(id=name, offset=offset, size=size, coff_switch_tail=16, rebuilt_symbol="_f", inputs=["src/f.c"],
                toolchain="synthetic", build_command="synthetic /O2", match={}, link_bindings={}, **more)
    if length is not None or entries is not None:
        unit["coff_switch_lengths"] = {"table": entries, "selector": length}
    return unit


class ProvedTests(unittest.TestCase):
    def proved(self, unit):
        return unit_tables.proved_tables(target(pe()), unit)

    def test_jump_tables_come_from_the_record(self):
        unit = switch(0x400, 10, {"$b": (0x418, 2), "$a": (0x40c, 3)})
        self.assertEqual(self.proved(unit), [(0x40c, 0x418), (0x418, 0x420)])
        del unit["match"]
        self.assertEqual(self.proved(unit), [])

    def test_missing_binding_is_refused(self):
        unit = switch(0x400, 10, {"$a": (0x40c, 3)})
        unit["link_bindings"] = {"$other": dict(va=0x100c, basis="synthetic")}
        with self.assertRaisesRegex(ValueError, "missing link address"):
            self.proved(unit)

    def test_table_outside_text_is_refused(self):
        for at, count in ((0x460, 2), (0x700, 1), (0x3f0, 1)):
            with self.subTest(at=at), self.assertRaisesRegex(ValueError, "outside the unit's code section"):
                self.proved(switch(0x400, 10, {"$a": (at, count)}))
        with self.assertRaisesRegex(ValueError, "after its function"):
            self.proved(switch(0x410, 10, {"$a": (0x400, 1)}))

    def test_invalid_counts_are_refused(self):
        for count in (0, -1, True, "3", None, 0x1001):
            with self.subTest(count=count), self.assertRaisesRegex(ValueError, "needs a count"):
                self.proved(switch(0x400, 10, {"$a": (0x40c, count)}))

    def test_a_count_written_beside_the_receipt_proves_nothing(self):
        for key in ("case_selectors", "case_dispatches"):
            unit = switch(0x400, 10, {"$a": (0x40c, 3)})
            unit["ltcg_link"][key] = {"$s": "$a"}
            unit["match"].update(selector_bytes={"$s": 5}, selector_lengths={"$s": 5}, switch_tail=[2, 5])
            self.assertEqual(self.proved(unit), [(0x40c, 0x418)])
        unit = coff(0x400, 33)
        unit["match"] = dict(switch_tail=[2, 5], coff_switch_lengths={"table": 2, "selector": 5})
        self.assertEqual(self.proved(unit), [])

    def test_a_selector_counts_from_its_recorded_length(self):
        unit = selector(0x400, 10, 0x40c, 3, 5)
        self.assertEqual(self.proved(unit), [(0x40c, 0x418), (0x418, 0x41d)])
        dispatch = selector(0x400, 10, 0x40c, 3, 5, key="case_dispatches")
        dispatch["link_bindings"]["$s"]["va"] -= 0x1b       # bound at the address less the lowest case value
        self.assertEqual(self.proved(dispatch), [(0x40c, 0x418), (0x418, 0x41d)])
        for each in (unit, dispatch):
            del each["match"]
            self.assertEqual(self.proved(each), [])

    def test_a_selector_without_its_jump_table_is_refused(self):
        unit = selector(0x400, 10, 0x40c, 3, 5)
        for change in (dict(case_selectors={}), dict(case_selectors={"$s": "$other"}), dict(tables={}),
                       dict(case_dispatches={"$s": "$a"}), dict(selector_lengths={"$a": 5})):
            broken = dict(unit, ltcg_link=dict(unit["ltcg_link"], **change))
            with self.subTest(change=change), self.assertRaisesRegex(ValueError, "no proved jump table"):
                self.proved(broken)
        for off in (-1, 1, 4):
            moved = selector(0x400, 10, 0x40c, 3, 5)
            moved["link_bindings"]["$s"]["va"] += off
            with self.subTest(off=off), self.assertRaisesRegex(ValueError, "directly follow"):
                self.proved(moved)

    def test_invalid_selector_lengths_are_refused(self):
        for length in (0, -1, True, "3", 3.0, None, 1025):
            with self.subTest(length=length), self.assertRaisesRegex(ValueError, "between 1 and 1024"):
                self.proved(selector(0x400, 10, 0x40c, 3, length))
            with self.subTest(length=length), self.assertRaisesRegex(ValueError, "between 1 and 1024"):
                self.proved(coff(0x400, 33, 2, length))
        with self.assertRaisesRegex(ValueError, "maps selector symbols"):
            unit = selector(0x400, 10, 0x40c, 3, 5)
            unit["ltcg_link"]["selector_lengths"] = [5]
            self.proved(unit)
        with self.assertRaisesRegex(ValueError, "outside the unit's code section"):
            self.proved(selector(0x400, 10, 0x40c, 3, 0x4d))    # one byte past the end of .text
        self.assertEqual(self.proved(selector(0x400, 10, 0x40c, 3, 0x4c))[1], (0x418, 0x464))

    def test_a_coff_switch_counts_both_tables(self):
        self.assertEqual(self.proved(coff(0x400, 33, 2, 5)), [(0x424, 0x42c), (0x42c, 0x431)])
        self.assertEqual(self.proved(coff(0x400, 32, 2, 5)), [(0x420, 0x428), (0x428, 0x42d)])
        self.assertEqual(self.proved(coff(0x400, 33)), [])
        unit = coff(0x400, 33, 2, 5)
        for broken in ({k: v for k, v in unit.items() if k != "coff_switch_tail"}, dict(unit, ltcg_link={}),
                       dict(unit, coff_switch_lengths={"table": 2}), dict(unit, coff_switch_lengths=[2, 5]),
                       dict(unit, coff_switch_lengths=None)):
            with self.subTest(broken=broken), self.assertRaisesRegex(ValueError, "checked COFF switch tail"):
                self.proved(broken)
        for entries in (0, 257, True):
            with self.subTest(entries=entries), self.assertRaisesRegex(ValueError, "between 1 and 256"):
                self.proved(coff(0x400, 33, entries, 5))


class TotalTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.folder = Path(tmp.name) / "pc"
        for name in ("src", "assembly_maps", "library_maps", "function_maps", "padding_maps"):
            (self.folder / name).mkdir(parents=True)
        (self.folder / "src/f.c").write_text("int f(void) { return 0; }\n")
        (self.folder / "basis.md").write_text("Synthetic compiler evidence.\n")
        self.item = target(pe())                                    # 100 bytes of code at 0x400
        self.sha = self.item["image"]["sha256"]
        self.write("function_maps/synthetic.txt", "400 400-40a\n430 430-440\n")

    def write(self, path, body):
        (self.folder / path).write_text(f"# Image SHA-256 {self.sha}\n{body}")

    def totals(self, *units):
        """(matched, candidate, total) bytes; the drawn map must agree with them."""
        for unit in units:
            unit["match"] = dict(bytes_sha256="11" * 32, inputs_sha256=inputs_digest(self.folder, unit, self.sha))
        self.item["units"] = list(units)
        result, report = summary(self.folder, self.item), build_report(self.folder, self.item)
        for key, name in (("total_bytes", "total_code"), ("matched_bytes", "matched_code")):
            self.assertEqual(report["measures"][name], str(result[key]))
            self.assertEqual(sum(int(u["measures"][name]) for u in report["units"]), result[key])
            self.assertEqual(sum(int(c["measures"][name]) for c in report["categories"]), result[key])
        return result["matched_bytes"], result["candidate_bytes"], result["total_bytes"]

    def test_tables_count_with_their_unit(self):
        tables = {"$a": (0x40c, 3)}
        self.assertEqual(self.totals(switch(0x400, 10, tables, **EVIDENCE)), (22, 0, 100))
        self.assertEqual(summary(self.folder, self.item)["matched_table_bytes"], 12)
        self.assertEqual(self.totals(switch(0x400, 10, tables)), (0, 22, 100))
        self.assertEqual(self.totals(switch(0x400, 10, {}, **EVIDENCE)), (10, 0, 100))
        self.assertNotIn("matched_table_bytes", summary(self.folder, self.item))

    def test_no_byte_counts_twice(self):
        f = switch(0x400, 10, {"$a": (0x40c, 3)}, **EVIDENCE)
        # Inside the unit's own size, and two symbols for overlapping tables.
        self.assertEqual(self.totals(switch(0x400, 0x18, {"$a": (0x40c, 3)}, **EVIDENCE)), (24, 0, 100))
        self.assertEqual(self.totals(switch(0x400, 14, {"$a": (0x40c, 3)}, **EVIDENCE)), (24, 0, 100))
        self.assertEqual(self.totals(switch(0x400, 10, {"$a": (0x40c, 3), "$b": (0x410, 3)}, **EVIDENCE)), (26, 0, 100))
        # Another unit covers four bytes of the table, verified or not.
        other = switch(0x410, 4, {}, name="g")
        self.assertEqual(self.totals(f, other), (18, 4, 100))
        self.assertEqual(self.totals(f, dict(other, **EVIDENCE)), (22, 0, 100))
        # A candidate's table over a verified unit's table, whichever comes first.
        late = switch(0x420, 4, {"$a": (0x424, 4)}, name="g")
        early = switch(0x400, 10, {"$a": (0x424, 4)})
        self.assertEqual(self.totals(early, dict(late, **EVIDENCE)), (20, 10, 100))
        # Padding and assembly stay out of the total and out of the matched bytes.
        self.write("padding_maps/synthetic.txt", "414-420\n")
        self.assertEqual(self.totals(f), (18, 0, 88))
        self.write("assembly_maps/synthetic.tsv", "40c-410\tcopy\tMMX\n")
        self.assertEqual(self.totals(f), (14, 0, 84))

    def test_a_candidate_written_in_assembly_brings_no_tables(self):
        self.write("assembly_maps/synthetic.tsv", "400-40a\tcopy\tMMX\n")
        self.assertEqual(self.totals(switch(0x400, 10, {"$a": (0x40c, 3)})), (0, 0, 90))

    def test_selector_tables_count_with_their_unit(self):
        for f in (selector(0x400, 10, 0x40c, 3, 5, **EVIDENCE),
                  selector(0x400, 10, 0x40c, 3, 5, key="case_dispatches", **EVIDENCE)):
            self.assertEqual(self.totals(f), (27, 0, 100))
            self.assertEqual(summary(self.folder, self.item)["matched_table_bytes"], 17)
            del f["ltcg_link"]["selector_lengths"]                  # the unit stays valid, its selector uncounted
            self.assertEqual(self.totals(f), (22, 0, 100))
        self.assertEqual(self.totals(coff(0x400, 33, 2, 5, **EVIDENCE)), (46, 0, 100))
        self.assertEqual(self.totals(coff(0x400, 33, 2, 5)), (0, 46, 100))
        self.assertEqual(self.totals(coff(0x400, 33, **EVIDENCE)), (33, 0, 100))

    def test_a_changed_or_added_length_makes_the_receipt_stale(self):
        for unit, holder, key in ((selector(0x400, 10, 0x40c, 3, 5, **EVIDENCE), "ltcg_link", "selector_lengths"),
                                  (coff(0x400, 33, 2, 5, **EVIDENCE), None, "coff_switch_lengths")):
            record = unit[holder] if holder else unit
            right = record[key]
            variants = [None, *(dict(right, **{name: right[name] + step}) for name in right for step in (-1, 1)), right]

            def write(value):
                record.pop(key, None)
                if value is not None:
                    record[key] = value
            for recorded in (right, None):                          # receipts made with the field and without it
                write(recorded)
                self.totals(unit)
                for value in variants:
                    write(value)
                    with self.subTest(key=key, recorded=recorded, value=value):
                        if value == recorded:
                            summary(self.folder, self.item)
                        else:
                            with self.assertRaisesRegex(ValueError, "changed build inputs"):
                                summary(self.folder, self.item)

    def test_a_measured_table_that_runs_into_something_stops_the_report(self):
        # The function's end and its selector's start; both selectors are 5 bytes long.
        for name, end, start, make in (
                ("linked", 0x40a, 0x418, lambda **more: selector(0x400, 10, 0x40c, 3, 5, **more)),
                ("coff", 0x41e, 0x428, lambda **more: coff(0x400, 30, 2, 5, **more))):
            for more in ({}, EVIDENCE):
                f = make(**more)
                with self.subTest(name=name, more=more):
                    self.totals(f, switch(start + 5, 4, {}, name="g"))                      # touching is fine
                    for at in (start, start + 4):
                        for other in ({}, EVIDENCE):
                            with self.assertRaisesRegex(ValueError, "runs into a unit"):
                                self.totals(f, switch(at, 4, {}, name="g", **other))
                        with self.assertRaisesRegex(ValueError, "runs into a jump table"):
                            self.totals(f, switch(end, 2, {"$a": (at, 2)}, name="g"))
                    self.write("padding_maps/synthetic.txt", f"{start + 4:x}-{start + 8:x}\n")
                    with self.assertRaisesRegex(ValueError, "runs into padding"):
                        self.totals(f)
                    self.write("padding_maps/synthetic.txt", "")
                    self.write("assembly_maps/synthetic.tsv", f"{start + 4:x}-{start + 8:x}\tcopy\tMMX\n")
                    with self.assertRaisesRegex(ValueError, "runs into an assembly routine"):
                        self.totals(f)
                    self.write("assembly_maps/synthetic.tsv", "")
                    self.write("library_maps/synthetic.tsv", f"{start + 4:x}-{start + 8:x}\tf\tidentical: a.obj\n")
                    with self.assertRaisesRegex(ValueError, "runs into a library function"):
                        self.totals(f)
                    self.write("library_maps/synthetic.tsv", "")
        # The jump table of a COFF switch is measured as well.
        with self.assertRaisesRegex(ValueError, "runs into a unit"):
            self.totals(coff(0x400, 30, 2, 5), switch(0x420, 4, {}, name="g"))
        # Two measured tables that share bytes, in two units and in one.
        self.item["units"] = [coff(0x400, 13, 2, 5), coff(0x40d, 3, 2, 5, name="g")]
        with self.assertRaisesRegex(ValueError, "runs into another table"):
            unit_tables.target_tables(self.folder, self.item)
        twice = selector(0x400, 10, 0x40c, 3, 5)
        twice["ltcg_link"]["case_selectors"]["$t"] = "$a"
        twice["ltcg_link"]["selector_lengths"]["$t"] = 5
        twice["link_bindings"]["$t"] = twice["link_bindings"]["$s"]
        with self.assertRaisesRegex(ValueError, "its tables overlap"):
            self.totals(twice)

    def test_a_table_outside_text_stops_the_report(self):
        with self.assertRaisesRegex(ValueError, "outside the unit's code section"):
            self.totals(switch(0x400, 10, {"$a": (0x460, 2)}, **EVIDENCE))


if __name__ == "__main__":
    unittest.main()
