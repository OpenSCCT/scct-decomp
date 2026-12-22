"""Catch-block resume labels and registered destructors, on synthetic COFF objects."""
import struct
import unittest

from link_coff_code_labels import with_code_labels
from link_x86 import link_function


def fixture(body, target):
    """An 8-byte _unit whose field at +3 refers to the target symbol, beside a second function."""
    header = struct.pack("<HHIIIHH", 0x14c, 2, 0, 126, 2, 0, 0)
    unit = struct.pack("<8sIIIIIIHHI", b".text", 0, 0, 8, 100, 108, 0, 1, 0, 0x60000020)
    other = struct.pack("<8sIIIIIIHHI", b".text", 0, 0, 8, 118, 0, 0, 0, 0, 0x60000020)
    symbols = struct.pack("<8sIhHBB", b"_unit", 0, 1, 0x20, 2, 0) + struct.pack("<8sIhHBB", *target, 0)
    return (header + unit + other + body + struct.pack("<IIH", 3, 1, 6) + b"\xc3" * 8 + symbols
            + struct.pack("<I", 4))


def unit(**bindings):
    return {"coff_code_labels": True, "rebuilt_symbol": "_unit", "link_bindings": bindings}


RESUME = (b"$L21104", 1, 1, 0, 6)
STATIC = (b"_$E2", 0, 2, 0x20, 3)
PLACE = {"va": 0x401020, "basis": "fixture"}


class CodeLabelTests(unittest.TestCase):
    def test_resume_label_is_rebased(self):
        obj = fixture(b"\xc3\x90\xb8\0\0\0\0\xc3", RESUME)
        self.assertEqual(link_function(with_code_labels(obj, unit()), "_unit", 8, 0x41000, {}),
                         b"\xc3\x90\xb8" + struct.pack("<I", 0x41001) + b"\xc3")

    def test_registered_destructor_takes_its_binding(self):
        obj = fixture(b"\xc3\x90\x68\0\0\0\0\xc3", STATIC)
        bindings = {"_$E2": PLACE}
        self.assertEqual(link_function(with_code_labels(obj, unit(**bindings)), "_unit", 8, 0x41000, bindings),
                         b"\xc3\x90\x68" + struct.pack("<I", 0x401020) + b"\xc3")

    def test_anything_else_is_refused(self):
        for body, target in ((b"\xc3\x90\xb9\0\0\0\0\xc3", RESUME), (b"\xc3\x90\xb8\0\0\0\0\xcc", RESUME),
                             (b"\xc3\x90\xb8\1\0\0\0\xc3", RESUME), (b"\xc3\x90\xb8\0\0\0\0\xc3", (b"_x", 1, 1, 0, 6)),
                             (b"\xc3\x90\xb8\0\0\0\0\xc3", STATIC), (b"\xc3\x90\x68\0\0\0\0\xc3", (b"_f", 0, 2, 0x20, 3))):
            with self.assertRaises(ValueError):
                with_code_labels(fixture(body, target), unit())
        for extra in ({"coff_code_labels": 1}, {"ltcg_link": {}}, {"link_bindings": None}):
            with self.assertRaises(ValueError):
                with_code_labels(fixture(b"\xc3\x90\xb8\0\0\0\0\xc3", RESUME), {**unit(), **extra})


if __name__ == "__main__":
    unittest.main()
