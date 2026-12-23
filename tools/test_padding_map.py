"""Padding is left out of a target's total only where it is proven to be fill between two functions."""

from pathlib import Path
import tempfile
import unittest

import padding_map
from bytematch import build_report
from progress import inputs_digest, summary
from test_progress import pe, target


LENGTHS = {0xC3: 1, 0xCC: 1, 0x55: 1, 0xC2: 3, 0xB8: 5, 0xE8: 5, 0xE9: 5, 0xEB: 2, 0x74: 2, 0xFF: 2}


def decode(data, start, end):
    """The few instructions of these tests, so that they need no disassembler."""
    found = []
    while start < end and data[start] in LENGTHS:
        found.append(data[start:start + LENGTHS[data[start]]])
        start += LENGTHS[data[start]]
    return found if start == end else None


class FindTests(unittest.TestCase):
    def find(self, body, functions, units=(), tables=()):
        return padding_map.find(bytes(body), [(0, len(body))], functions, list(units), list(tables), decode)

    def test_fill_between_two_functions(self):
        for fill in (0x90, 0xCC):
            body = b"\xc3" * 10 + bytes([fill]) * 6 + b"\xc3" * 16
            self.assertEqual(self.find(body, [(0, [(0, 10)]), (16, [(16, 32)])]), [(10, 16)])
            self.assertEqual(self.find(body, [], [(0, 10), (16, 32)]), [(10, 16)])

    def test_everything_else_stays_in_the_total(self):
        code, nops = b"\xc3" * 10, b"\x90" * 6
        functions = [(0, [(0, 10)]), (16, [(16, 32)])]
        self.assertEqual(self.find(code + b"\x8b\xc1\x90\x90\x90\x90" + code + nops, functions), [])  # other bytes in the gap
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

    def filler(self, text, code=b"\x55\xc3", behind=b"\x55" * 16):
        """What is found for a run of these bytes between a function that ends in `code` and a function at 32."""
        run = bytes.fromhex(text)
        begin = 32 - len(run) - len(code)
        return self.find(bytes(begin) + code + run + behind, [(begin, [(begin, begin + len(code))]), (32, [(32, 33)])])

    def test_every_documented_no_operation(self):
        for text in ("8bff", "8bf6", "8d4900", "8d7600", "8d642400", "8d742600", "8d9b00000000", "8db600000000",
                     "8dbf00000000", "8da42400000000", "8db42600000000", "8dbc2700000000", "0500000000",
                     "8bff90", "908db42600000000", "8d76008dbc2700000000", "8da424000000000500000000",
                     "8da424000000008da4240000000090"):
            with self.subTest(text=text):
                self.assertEqual(self.filler(text), [(32 - len(text) // 2, 32)])

    def test_other_instructions_are_no_filler(self):
        for text in ("8d4901",                      # lea ecx, [ecx+1]
                     "8d4100",                      # lea eax, [ecx+0] writes another register
                     "8d9b00000001", "8bc1",
                     "0500000001",                  # add eax with a value
                     "0500000000" * 2, "900500000000", "050000000090",      # not a form of npad
                     "8bffcc", "cc90", "90cc",      # an int3 is no no-operation
                     "8d49", "8da424000000",        # cut short
                     "8da42400000000" * 2 + "8bff"):    # 16 bytes, as long as the alignment
            with self.subTest(text=text):
                self.assertEqual(self.filler(text), [])

    def test_a_no_operation_needs_a_boundary_with_a_function(self):
        code, run = b"\x55\xc3", b"\x8d\x49\x00"
        body = code + run + b"\x55" * 16                       # the next function starts at 5
        self.assertEqual(self.find(body, [(0, [(0, 2)]), (5, [(5, 21)])]), [])
        body = b"\x55" * 12 + b"\xc3" + run + b"\x55" * 16     # a boundary where nothing starts
        self.assertEqual(self.find(body, [(0, [(0, 13)])]), [])
        self.assertEqual(self.find(body, [(0, [(0, 13)]), (16, [(16, 17)])]), [(13, 16)])
        self.assertEqual(self.find(body, [(16, [(16, 17)])]), [])                       # nothing owns the code before it
        # The run goes on behind the mapped start, so that start is wrong.
        self.assertEqual(self.filler("8d4900", behind=bytes.fromhex("8da42400000000") + b"\x55" * 9), [])

    def test_the_code_before_a_no_operation_must_stop(self):
        for text in ("55c3", "c20800", "e9f0ffffff", "ebf0", "ffe1", "ff20", "cc", "c3cc", "7401c3c3",
                     "7400c3",          # leads to the last instruction, which stops
                     "7404c3"):         # leads to the next function
            with self.subTest(text=text):
                self.assertEqual(self.filler("8d4900", bytes.fromhex(text)), [(29, 32)])
        for text in ("c355", "7400",
                     "b8000000c3",      # a ret only by its last byte
                     "e800000000",      # a call, which may return
                     "ffd1",            # an indirect call
                     "7401c3",          # leads to the run
                     "e900000100",      # leads to code that no map knows
                     "7405c3",          # leads behind the start of the next function
                     "00c3"):           # cannot be decoded
            with self.subTest(text=text):
                self.assertEqual(self.filler("8d4900", bytes.fromhex(text)), [])

    def test_every_owner_of_the_code_must_stop(self):
        body = b"\x55" * 8 + bytes.fromhex("b8000000c3") + b"\x8d\x49\x00" + b"\x55" * 16
        functions = [(12, [(12, 13)]), (16, [(16, 17)])]
        self.assertEqual(self.find(body, functions), [(13, 16)])
        self.assertEqual(self.find(body, functions, [(0, 13)]), [])

    def test_a_no_operation_inside_a_unit_or_function_is_code(self):
        body = b"\x55" * 12 + b"\xc3\x8d\x49\x00" + b"\x55" * 16
        functions = [(0, [(0, 13)]), (16, [(16, 17)])]
        self.assertEqual(self.find(body, functions, [(0, 32)]), [])
        self.assertEqual(self.find(body, functions, [(0, 14)]), [])
        self.assertEqual(self.find(body, [(0, [(0, 32)]), functions[1]]), [])

    def test_filler_in_front_of_a_proved_switch_table(self):
        table = bytes(8)
        for text in ("90", "8bff", "8d4900"):
            run = bytes.fromhex(text)
            end = 9 + len(run) + 3 & ~3
            code = b"\x55" * (end - len(run) - 1) + b"\xc3"
            body = code + run + table
            functions = [(0, [(0, len(code))])]
            with self.subTest(text=text):
                self.assertEqual(self.find(body, functions), [])                    # nothing proves the table
                self.assertEqual(self.find(body, functions, tables=[(end, end + 8)]), [(len(code), end)])
                self.assertEqual(self.find(body, functions, tables=[(end + 4, end + 8)]), [])
                self.assertEqual(self.find(body, functions, [(0, end)], [(end, end + 8)]), [])
                falls = code[:-1] + b"\x55" + run + table
                self.assertEqual(self.find(falls, functions, tables=[(end, end + 8)]), [])
        for run in (b"\xcc", b"\x90" * 4, b"\x00"):                                 # no filler, too long, data
            body = b"\x55" * (15 - len(run)) + b"\xc3" + run + table
            self.assertEqual(self.find(body, [(0, [(0, 16 - len(run))])], tables=[(16, 24)]), [])
        body = b"\x55\xc3\x90" + bytes(8)                                             # a table off its boundary
        self.assertEqual(self.find(body, [(0, [(0, 2)])], tables=[(3, 11)]), [])
        body = bytes(5) + b"\x8d\x49\x00" + bytes(8)                                  # between two tables
        self.assertEqual(self.find(b"\x55\xeb\xfd\x90" + body, [(0, [(0, 3)])], tables=[(4, 9), (12, 20)]), [(3, 4), (9, 12)])

    def test_the_real_disassembler(self):
        try:
            import capstone  # noqa: F401
        except ImportError:
            self.skipTest("Capstone is not installed")
        code = bytes.fromhex("55b8000000c3e800000000c20800")
        self.assertEqual([len(i) for i in padding_map.instructions(code, 0, len(code))], [1, 5, 5, 3])
        self.assertIsNone(padding_map.instructions(code, 0, 4))


class MapTests(unittest.TestCase):
    def test_invalid_maps_are_refused(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "map.txt"
            head = "# Image SHA-256 " + "a" * 64 + "\n"
            path.write_text(head + "a-10\n1f-20\n21-24\n")
            self.assertEqual(padding_map.load(path, "a" * 64), [(10, 16), (31, 32), (33, 36)])
            with self.assertRaisesRegex(ValueError, "another image"):
                padding_map.load(path, "b" * 64)
            for bad in ("1f-20\na-10\n", "a-11\n", "0-10\n", "10-10\n", "0xa-10\n", "a-10\nc-10\n", "a\n",
                        "10-14\n", "f-14\n", "11-13\n", "21-24 table\n"):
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

    def test_filler_in_front_of_a_table_needs_the_proof(self):
        with tempfile.TemporaryDirectory() as tmp:
            folder = Path(tmp)
            (folder / "padding_maps").mkdir()
            item = target(pe())
            section = item["image"]["executable_sections"][0]
            va = section["address"] + 0x410 - section["offset"]
            unit = dict(id="f", offset=0x400, size=0xE, match={}, link_bindings={"$L1": dict(va=va + 4)},
                        ltcg_link={"tables": {"$L1": 2}})
            item["units"] = [unit]
            path = folder / "padding_maps/synthetic.txt"
            path.write_text(f"# Image SHA-256 {item['image']['sha256']}\n40e-410\n411-414\n41d-420\n421-424\n")
            padding = lambda *units: padding_map.target_padding(folder, item, units)
            self.assertEqual(padding((0x400, 0x40E)), [(0x40E, 0x410), (0x411, 0x414), (0x41D, 0x420)])
            self.assertEqual(padding((0x400, 0x412)), [(0x41D, 0x420)])       # a unit takes the bytes back
            del unit["match"]                                                   # no receipt proves the table
            self.assertEqual(padding((0x400, 0x40E)), [(0x40E, 0x410), (0x41D, 0x420)])


if __name__ == "__main__":
    unittest.main()
