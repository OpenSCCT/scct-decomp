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
            unit["match"].update(selector_bytes={"$s": 5}, switch_tail=[2, 5])
            self.assertEqual(self.proved(unit), [(0x40c, 0x418)])
        unit = dict(id="f", offset=0x400, size=33, coff_switch_tail=16, match=dict(switch_tail=[2, 5]))
        self.assertEqual(self.proved(unit), [])


class TotalTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.folder = Path(tmp.name) / "pc"
        for name in ("src", "assembly_maps", "function_maps", "padding_maps"):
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

    def test_a_table_outside_text_stops_the_report(self):
        with self.assertRaisesRegex(ValueError, "outside the unit's code section"):
            self.totals(switch(0x400, 10, {"$a": (0x460, 2)}, **EVIDENCE))


if __name__ == "__main__":
    unittest.main()
