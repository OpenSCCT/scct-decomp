"""Padding is left out of a target's total only where it is proven to be fill between two functions."""

from pathlib import Path
import tempfile
import unittest

import padding_map
from bytematch import build_report
from progress import inputs_digest, summary
from test_progress import pe, target


class FindTests(unittest.TestCase):
    def find(self, body, functions, units=()):
        return padding_map.find(bytes(body), [(0, len(body))], functions, list(units))

    def test_fill_between_two_functions(self):
        for fill in (0x90, 0xCC):
            body = b"\xc3" * 10 + bytes([fill]) * 6 + b"\xc3" * 16
            self.assertEqual(self.find(body, [(0, [(0, 10)]), (16, [(16, 32)])]), [(10, 16)])
            self.assertEqual(self.find(body, [], [(0, 10), (16, 32)]), [(10, 16)])

    def test_everything_else_stays_in_the_total(self):
        code, nops = b"\xc3" * 10, b"\x90" * 6
        functions = [(0, [(0, 10)]), (16, [(16, 32)])]
        self.assertEqual(self.find(code + b"\x8b\xff\x90\x90\x90\x90" + code + nops, functions), [])  # other bytes in the gap
        self.assertEqual(self.find(code + b"\x90\x90\x90\xcc\xcc\xcc" + code + nops, functions), [])  # two kinds of fill
        self.assertEqual(self.find(code + b"\0" * 6 + code + nops, functions), [])                    # not a fill byte
        self.assertEqual(self.find(code + nops + code + nops, functions[:1]), [])                     # no function starts there
        self.assertEqual(self.find(code + nops + code + nops, functions[1:]), [])                     # nothing ends there
        self.assertEqual(self.find(code + nops + code + nops, [(0, [(0, 12)]), functions[1]]), [(12, 16)])
        self.assertEqual(self.find(code + b"\x90" * 5 + code, [(0, [(0, 10)]), (15, [(15, 25)])]), [])  # not on a boundary
        self.assertEqual(self.find(code[:1] + b"\x90" * 31, [(0, [(0, 1)]), (32, [(32, 33)])]), [])     # a function start past the end
        self.assertEqual(self.find(code[:1] + b"\x90" * 31 + code, [(0, [(0, 1)]), (32, [(32, 42)])]), [])  # longer than alignment

    def test_fill_behind_a_proved_switch_table(self):
        body = b"\xc3" * 10 + b"\x01\x00" + b"\x90" * 4 + b"\xc3" * 16
        functions = [(0, [(0, 10)]), (16, [(16, 32)])]
        find = lambda *tables: padding_map.find(body, [(0, 32)], functions, [], list(tables))
        self.assertEqual(find(), [])                       # nothing proves what stands before the run
        self.assertEqual(find((10, 12)), [(12, 16)])
        self.assertEqual(find((10, 11)), [])               # a table that ends too early
        self.assertEqual(find((10, 13)), [(13, 16)])       # the table keeps its own bytes
        self.assertEqual(find((10, 16)), [])
        # A table is no function: the run before it stays in the total.
        body = b"\xc3" * 10 + b"\x90" * 6 + b"\x00" * 16
        self.assertEqual(padding_map.find(body, [(0, 32)], functions[:1], [], [(16, 32)]), [])


class MapTests(unittest.TestCase):
    def test_invalid_maps_are_refused(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "map.txt"
            head = "# Image SHA-256 " + "a" * 64 + "\n"
            path.write_text(head + "a-10\n1f-20\n")
            self.assertEqual(padding_map.load(path, "a" * 64), [(10, 16), (31, 32)])
            with self.assertRaisesRegex(ValueError, "another image"):
                padding_map.load(path, "b" * 64)
            for bad in ("1f-20\na-10\n", "a-11\n", "0-10\n", "10-10\n", "0xa-10\n", "a-10\nc-10\n", "a\n"):
                path.write_text(head + bad)
                with self.assertRaisesRegex(ValueError, "invalid padding interval"):
                    padding_map.load(path, "a" * 64)

    def test_a_unit_takes_its_bytes_back(self):
        padding = [(10, 16), (30, 32), (60, 64)]
        self.assertEqual(padding_map.uncovered(padding, []), padding)
        self.assertEqual(padding_map.uncovered(padding, [(0, 10), (16, 30), (40, 61)]), padding[:2])
        self.assertEqual(padding_map.uncovered(padding, [(0, 64)]), [])

    def test_totals_and_the_drawn_map_leave_padding_out(self):
        with tempfile.TemporaryDirectory() as tmp:
            folder = Path(tmp) / "pc"
            for name in ("src", "padding_maps", "function_maps"):
                (folder / name).mkdir(parents=True)
            (folder / "src/f.c").write_text("int f(void) { return 0; }\n")
            (folder / "basis.md").write_text("Synthetic compiler evidence.\n")
            item = target(pe())                                    # 100 bytes of code at 0x400
            sha = item["image"]["sha256"]
            unit = dict(id="f", offset=1024, size=10, rebuilt_offset=0, inputs=["src/f.c"], toolchain="synthetic",
                        build_command="synthetic /O2",
                        recipe_evidence=dict(compiler="synthetic", flags=["/O2"], basis="basis.md"))
            unit["match"] = dict(bytes_sha256="11" * 32, inputs_sha256=inputs_digest(folder, unit, sha))
            item["units"] = [unit]
            (folder / "function_maps/synthetic.txt").write_text(f"# Image SHA-256 {sha}\n410 410-420\n")
            self.assertNotIn("padding_bytes", summary(folder, item))
            (folder / "padding_maps/synthetic.txt").write_text(f"# Image SHA-256 {sha}\n40a-410\n42c-430\n")
            result = summary(folder, item)
            self.assertEqual((result["total_bytes"], result["padding_bytes"], result["percent"]), (90, 10, 11.111111))
            report = build_report(folder, item)
            self.assertEqual(report["measures"]["total_code"], "90")
            self.assertEqual(sum(int(u["measures"]["total_code"]) for u in report["units"]), 90)
            unit["size"] = 12                                      # the unit now covers a listed run
            unit["match"]["inputs_sha256"] = inputs_digest(folder, unit, sha)
            self.assertEqual(summary(folder, item)["total_bytes"], 96)
            (folder / "padding_maps/synthetic.txt").write_text(f"# Image SHA-256 {sha}\n7fc-800\n")
            with self.assertRaisesRegex(ValueError, "padding outside"):
                summary(folder, item)


if __name__ == "__main__":
    unittest.main()
