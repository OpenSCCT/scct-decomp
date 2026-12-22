"""ThrowInfo records on a synthetic COFF object and a synthetic retail image."""
import struct
import unittest
from unittest import mock

import link_coff_throw_info
from link_coff_throw_info import with_throw_info
from link_x86 import link_function

# _unit pushes __TI1; __TI1 -> __CTA1 -> ??_R0
RETAIL = {0x5000: struct.pack("<IIII", 0, 0, 0, 0x5010), 0x5010: struct.pack("<II", 1, 0x5020),
          0x5020: struct.pack("<II", 0x7000, 0) + b".Hx\0"}


def fixture(name=b".Hx\0"):
    bodies = [b"\x68" + bytes(4) + b"\xc3", bytes(16), struct.pack("<II", 1, 0), bytes(8) + name]
    targets = [(1, 1), (12, 2), (4, 3), (0, 4)]
    flags = [0x60000020, 0x40000040, 0x40000040, 0xc0000040]
    names = [(b"_unit", 1, 0x20), (b"__TI1", 2, 0), (b"__CTA1", 3, 0), (b"??_R0", 4, 0), (b"_vt", 0, 0)]
    at, headers, data = 20 + 40 * 4, b"", b""
    for body, flag in zip(bodies, flags):
        headers += struct.pack("<8sIIIIIIHHI", b".x", 0, 0, len(body), at, at + len(body), 0, 1, 0, flag)
        data += body + struct.pack("<IIH", *targets[len(headers) // 40 - 1], 6)
        at += len(body) + 10
    symbols = b"".join(struct.pack("<8sIhHBB", n, 0, s, k, 2, 0) for n, s, k in names)
    return struct.pack("<HHIIIHH", 0x14c, 4, 0, at, 5, 0, 0) + headers + data + symbols + struct.pack("<I", 4)


def read(_, address, size):
    return RETAIL[address][:size]


UNIT = {"coff_throw_info": True, "rebuilt_symbol": "_unit",
        "link_bindings": {"__TI1": {"va": 0x5000, "basis": "fixture"}}}


@mock.patch.object(link_coff_throw_info, "file_pe_data", read)
class ThrowInfoTests(unittest.TestCase):
    def test_equal_records_link_to_the_retail_address(self):
        obj = with_throw_info(fixture(), UNIT, b"image")
        self.assertEqual(link_function(obj, "_unit", 6, 0x401000, UNIT["link_bindings"]), b"\x68\x00\x50\x00\x00\xc3")

    def test_another_type_or_no_binding_is_refused(self):
        with self.assertRaisesRegex(ValueError, "differs from retail"):
            with_throw_info(fixture(b".Hy\0"), UNIT, b"image")
        with self.assertRaisesRegex(ValueError, "missing link address"):
            with_throw_info(fixture(), {**UNIT, "link_bindings": {}}, b"image")
        with self.assertRaises(ValueError):
            with_throw_info(fixture(), UNIT, None)
        with self.assertRaises(ValueError):
            with_throw_info(fixture(), {**UNIT, "ltcg_link": {}}, b"image")


if __name__ == "__main__":
    unittest.main()
