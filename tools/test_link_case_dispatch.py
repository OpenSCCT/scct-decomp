import struct
import unittest

from images import inspect
from link_case_dispatch import _bounds, neutral, selector_data
from progress import built_unit_bytes
from test_link_image import BASE, image

ADDRESS = BASE + 0x1000
TABLE = ADDRESS + 0x40


class CaseDispatchTests(unittest.TestCase):
    def build(self, compare, selector, *, low=0, load=0x88, jump=0x8d, branch=b"\x77\x0e", entries=3, tail=b""):
        """compare; ja; movzx ecx, [eax + selector - low]; jmp [ecx*4 + table]; two arms."""
        head = compare + branch + b"\x0f\xb6" + bytes([load])
        site, arms = len(head), len(head) + 11
        body = (head + struct.pack("<I", TABLE + 4 * entries - low) + b"\xff\x24" + bytes([jump])
                + struct.pack("<I", TABLE) + b"\xc3\x90\xc3")
        targets = struct.pack("<3I", ADDRESS, ADDRESS + arms, ADDRESS + arms + 2)
        self.raw = image(body.ljust(0x40, b"\x90") + targets + selector + tail)
        self.link = {"roots": ["_switch"], "stubs": [], "rebuilt_address": ADDRESS, "rebuilt_offset": 0x200,
                     "symbols": {"selector": TABLE + 12 - low, "targets": TABLE}, "tables": {"targets": entries},
                     "case_dispatches": {"selector": "targets"},
                     "fields": [[site, "abs", "selector"], [site + 7, "abs", "targets"]]}
        self.unit = {"id": "dispatch", "offset": 0x200, "size": len(body), "rebuilt_symbol": "_switch",
                     "ltcg_link": self.link,
                     "link_bindings": {name: {"va": va, "basis": "fixture"} for name, va in self.link["symbols"].items()}}
        return body

    def place(self, rebuilt=None, original=None):
        original = original or self.raw
        return built_unit_bytes({"image": inspect(original)}, self.unit, rebuilt or self.raw, original)

    def refuse(self, error, changes):
        """Each {file offset: byte} change is refused in either image and in both at once."""
        other = bytearray(self.raw)
        for at, value in changes.items():
            other[at] = value
        for images in ((other, None), (None, other), (other, other)):
            with self.assertRaisesRegex(ValueError, error):
                self.place(*(x and bytes(x) for x in images))

    def test_every_compare_encoding(self):
        for compare in ("83f802", "3d02000000", "81f802000000"):
            with self.subTest(compare=compare):
                body = self.build(bytes.fromhex(compare), bytes([2, 0, 1]))
                self.assertEqual(self.place(), body)

    def test_a_near_branch(self):
        body = self.build(bytes.fromhex("3d02000000"), bytes([2, 0, 1]), branch=bytes.fromhex("0f870e000000"))
        self.assertEqual(self.place(), body)

    def test_a_wide_compare_bounds_the_selector(self):
        body = self.build(bytes.fromhex("3df3000000"), bytes([2, 0]) * 122)
        self.assertEqual(self.place(), body)
        # The byte for the highest case value is read and checked too.
        for side in ({"rebuilt": 1}, {"original": 1}):
            other = bytearray(self.raw)
            other[0x24c + 0xf3] = 1
            with self.assertRaisesRegex(ValueError, "differ from retail"):
                self.place(**{key: bytes(other) for key in side})
        self.refuse("outside the jump table", {0x24c + 0xf3: 3})
        self.refuse("beyond its code section", {0x202: 4})
        self.refuse("beyond its code section", {0x204: 0x80})

    def test_instructions_between_the_compare_and_the_branch(self):
        for between in ("896c2408", "5657", "c6833412000000", "c70100000042c70200000042", "d95c241c", "8bd1"):
            with self.subTest(between=between):
                body = self.build(bytes.fromhex("83f802" + between), bytes([2, 0, 1]))
                self.assertEqual(self.place(), body)

    def test_a_compare_far_before_the_branch(self):
        """Retail's 0xc7e80 has 67 bytes from the compare to the branch. The search ends at 80."""
        store = bytes.fromhex("d95c2424")
        for between, accepted in ((store * 16, True), (store * 19, True), (store * 20, False),
                                  (store * 8 + b"\x85\xc0" + store * 8, False)):    # test eax, eax writes flags
            code = bytes.fromhex("83f802") + between
            with self.subTest(distance=len(code)):
                if accepted:
                    self.assertEqual(_bounds(code + bytes(16), len(code), 0), (2, 0))
                else:
                    with self.assertRaisesRegex(ValueError, "one unsigned bounds compare"):
                        _bounds(code + bytes(16), len(code), 0)

    def test_flag_and_index_writers_are_refused(self):
        for between in ("03d1", "8bc1", "b000", "0fb6c1", "a134120000", "dbf1", "40", "85c0", "e800000000", "f7d9"):
            with self.subTest(between=between):
                self.build(bytes.fromhex("83f802" + between), bytes([2, 0, 1]))
                with self.assertRaisesRegex(ValueError, "one unsigned bounds compare"):
                    self.place()

    def test_an_unadjusted_index_needs_its_lea(self):
        # lea ecx, [eax - 1bh]; cmp ecx, 2; ja; movzx ecx, [eax + selector - 1bh]
        for compare in ("8d48e583f902", "8d88e5ffffff83f902", "8d48e581f902000000"):
            with self.subTest(compare=compare):
                body = self.build(bytes.fromhex(compare), bytes([2, 0, 1]), low=0x1b)
                self.assertEqual(self.place(), body)
        self.build(bytes.fromhex("8d48e583f902"), bytes([2, 0, 1]), low=0x1b)
        self.refuse("directly follow", {0x202: 0xe4})
        self.refuse("one unsigned bounds compare", {0x201: 0x49})   # adjusts another register
        self.refuse("one unsigned bounds compare", {0x204: 0xfa})   # compares another register
        self.build(bytes.fromhex("83f902"), bytes([2, 0, 1]), low=0x1b)
        with self.assertRaisesRegex(ValueError, "one unsigned bounds compare"):
            self.place()

    def test_the_selector_follows_the_table(self):
        self.build(bytes.fromhex("3d02000000"), bytes([0, 2, 0, 1]))
        self.link["symbols"]["selector"] += 1
        self.unit["link_bindings"]["selector"]["va"] += 1
        other = bytearray(self.raw)
        other[0x20a] += 1
        with self.assertRaisesRegex(ValueError, "directly follow"):
            self.place(bytes(other), bytes(other))

    def test_changed_dispatches(self):
        self.build(bytes.fromhex("3d02000000"), bytes([2, 0, 1]))
        self.refuse("unsigned bounds branch", {0x205: 0x7f})        # jg
        self.refuse("default branch", {0x206: 0x80})
        self.refuse("default branch", {0x206: 0x7f})
        self.refuse("byte lookup", {0x208: 0xbe})                   # movsx
        self.refuse("byte lookup", {0x210: 0x85})                   # jumps by another register
        self.refuse("one unsigned bounds compare", {0x209: 0x89})   # looks up another index
        self.refuse("one unsigned bounds compare", {0x200: 0x2d})   # sub eax, 2
        self.refuse("operands disagree|does not refer", {0x20a: 0})
        self.refuse("outside the jump table", {0x24d: 3})

    def test_selector_bytes_must_equal_retail(self):
        self.build(bytes.fromhex("3d02000000"), bytes([2, 0, 1]))
        other = bytearray(self.raw)
        other[0x24d] = 2
        with self.assertRaisesRegex(ValueError, "differ from retail"):
            self.place(rebuilt=bytes(other))
        with self.assertRaisesRegex(ValueError, "differ from retail"):
            self.place(original=bytes(other))
        with self.assertRaisesRegex(ValueError, "truncated"):
            self.place(rebuilt=self.raw[:0x24e])

    def test_a_recorded_length_must_be_the_one_retail_compares(self):
        for compare, low, count in (("3df3000000", 0, 244), ("8d48e583f902", 0x1b, 3)):
            body = self.build(bytes.fromhex(compare), (bytes([2, 0, 1]) * 82)[:count], low=low)
            self.link["selector_lengths"] = {"selector": count}
            self.assertEqual(self.place(), body)
            for wrong in (count - 1, count + 1, 0, True, float(count), str(count), None):
                self.link["selector_lengths"] = {"selector": wrong}
                with self.subTest(wrong=wrong), self.assertRaisesRegex(ValueError, "differs from the bounds compare"):
                    self.place()
            for wrong in ({"targets": count}, {"selector": count, "other": 1}, [], None):
                self.link["selector_lengths"] = wrong
                with self.subTest(wrong=wrong), self.assertRaisesRegex(ValueError, "lengths of checked selector tables"):
                    self.place()

    def test_records(self):
        for key, value in (("case_dispatches", {}), ("case_dispatches", []), ("case_dispatches", {"selector": "other"}),
                           ("case_dispatches", {"targets": "targets"}), ("tables", {"targets": 0}),
                           ("constants", {"selector": 3}), ("case_selectors", {"selector": "targets"})):
            with self.subTest(key=key, value=value):
                self.build(bytes.fromhex("83f802"), bytes([2, 0, 1]))
                self.link[key] = value
                with self.assertRaises(ValueError):
                    self.place()
        self.build(bytes.fromhex("83f802"), bytes([2, 0, 1]))
        self.link["fields"][1][0] += 1
        with self.assertRaisesRegex(ValueError, "followed by its jump table operand"):
            self.place()

    def test_record_errors_are_named(self):
        for changes, error in (({"tables": {"targets": True}}, "between 1 and 256"),
                               ({"tables": {"targets": 257}}, "between 1 and 256"),
                               ({"symbols": {"targets": TABLE}}, "both addresses")):
            with self.subTest(changes=changes), self.assertRaisesRegex(ValueError, error):
                self.build(bytes.fromhex("83f802"), bytes([2, 0, 1]))
                self.link.update(changes)
                self.place()

    def test_the_tables_share_the_code_section(self):
        body = self.build(bytes.fromhex("83f802"), bytes([2, 0, 1]))
        given = dict(image=self.raw, address=ADDRESS, size=len(body), site=8, operand=TABLE + 12, table=TABLE, entries=3)

        def read(**changes):
            return selector_data(**{**given, **changes})

        self.assertEqual(read(), bytes([2, 0, 1]))
        for table in (ADDRESS, BASE + 0x2000):      # inside the function, or in the data section
            with self.assertRaisesRegex(ValueError, "share one read-execute"):
                read(table=table)
        writable = bytearray(self.raw)
        writable[0x40 + 24 + 0xe0 + 39] |= 0x80
        with self.assertRaisesRegex(ValueError, "share one read-execute"):
            read(image=bytes(writable))
        for site in (4, len(body) - 10):
            with self.assertRaisesRegex(ValueError, "outside the function"):
                read(site=site)

    def test_instruction_lengths(self):
        for text, writes in (("896c2408", None), ("8b0c8534120000", 1), ("8b0d34120000", 1), ("8a6101", 0),
                             ("66c7010100", None), ("66b90100", 1), ("c7050000000001000000", None), ("8d4c2404", 1),
                             ("dd5c2408", None), ("d9c9", None), ("55", 4), ("a334120000", None)):
            with self.subTest(text=text):
                code = bytes.fromhex(text)
                self.assertEqual(neutral(code + bytes(16), 0), (len(code), writes))
        for text in ("dfe0", "dae9", "8f00", "0f94c0", "8dc1", "ff30"):
            with self.subTest(text=text):
                self.assertIsNone(neutral(bytes.fromhex(text) + bytes(16), 0))


if __name__ == "__main__":
    unittest.main()
