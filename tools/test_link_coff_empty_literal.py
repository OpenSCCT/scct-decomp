"""Empty narrow literals of VC6 objects, on a synthetic COFF object and a synthetic retail image."""
import struct
import unittest

from link_coff_empty_literal import with_empty_literals
from link_x86 import link_function

CODE, DATA = 0x401000, 0x402000
LITERAL = "??_C@_00A@?$AA@"


def fixture(symbol=LITERAL.encode(), name=b".bss", flags=0xc0301080, size=1, raw=False, addend=0, mode=6, value=0,
            storage=2, kind=0, extra=0):
    """_unit is push offset <literal>; push offset <literal>; ret."""
    code = b"\x68" + struct.pack("<I", addend) + b"\x68" + bytes(4) + b"\xc3"
    at = 20 + 40 * 2
    relocs = b"".join(struct.pack("<IIH", *ref) for ref in ((1, 1, mode), (6, 1, 6)))
    tail = at + len(code) + len(relocs)
    headers = struct.pack("<8sIIIIIIHHI", b".text", 0, 0, len(code), at, at + len(code), 0, 2, 0, 0x60501020)
    headers += struct.pack("<8sIIIIIIHHI", name, 0, 0, size, tail if raw else 0, tail if extra else 0, 0, extra, 0, flags)
    data = code + relocs + b"\0" * size * raw
    strings, symbols = bytearray(4), b""
    for text, position, section, sort, cls in ((b"_unit", 0, 1, 0x20, 2), (symbol, value, 2, kind, storage)):
        symbols += struct.pack("<IIIhHBB", 0, len(strings), position, section, sort, cls, 0)
        strings += text + b"\0"
    struct.pack_into("<I", strings, 0, len(strings))
    return struct.pack("<HHIIIHH", 0x14c, 2, 0, at + len(data), 2, 0, 0) + headers + data + symbols + bytes(strings)


def image(data=b"text\0\0\0\0" + bytes(8), flags=0xc0000040):
    """A PE whose second section holds data; its last 0x100 bytes have no place in the file."""
    result = bytearray(0x600)
    result[:2], result[0x40:0x44] = b"MZ", b"PE\0\0"
    struct.pack_into("<I", result, 0x3c, 0x40)
    struct.pack_into("<HHIIIHH", result, 0x44, 0x14c, 2, 0, 0, 0, 0xe0, 0x102)
    struct.pack_into("<H", result, 0x58, 0x10b)
    struct.pack_into("<I", result, 0x58 + 28, 0x400000)
    for k, (size, flag) in enumerate(((0x200, 0x60000020), (0x300, flags))):
        struct.pack_into("<8sIIIIIIHHI", result, 0x138 + 40 * k, b".s", size, 0x1000 * (k + 1), 0x200, 0x200 * (k + 1),
                         0, 0, 0, 0, flag)
    result[0x400:0x400 + len(data)] = data
    return bytes(result)


def unit(va=DATA + 8, symbol=LITERAL, **extra):
    return {"coff_empty_literals": True, "rebuilt_symbol": "_unit",
            "link_bindings": {symbol: {"va": va, "basis": "fixture"}}, **extra}


class EmptyLiteralTests(unittest.TestCase):
    def refuse(self, error, obj=None, record=None, original=None):
        with self.assertRaisesRegex(ValueError, error):
            with_empty_literals(obj or fixture(), record or unit(), original or image())

    def test_an_empty_literal_links_to_its_retail_address(self):
        obj = with_empty_literals(fixture(), unit(), image())
        operand = struct.pack("<I", DATA + 8)
        self.assertEqual(link_function(obj, "_unit", 11, CODE, unit()["link_bindings"]),
                         b"\x68" + operand + b"\x68" + operand + b"\xc3")

    def test_the_plain_linker_refuses_the_same_object(self):
        with self.assertRaisesRegex(ValueError, "read-only constant"):
            link_function(fixture(), "_unit", 11, CODE, unit()["link_bindings"],
                          read_constant=lambda *_: b"\0", read_writable_string=lambda *_: b"\0")

    def test_retail_must_hold_the_empty_string(self):
        self.refuse("not empty in retail", record=unit(DATA))
        self.refuse("not empty in retail", original=image(b"\0" * 8 + b"x"))
        self.refuse("aligned", record=unit(DATA + 5))
        self.refuse("outside a file-backed writable", record=unit(DATA + 0x200))        # the zero-filled tail
        self.refuse("outside a file-backed writable", original=image(flags=0x40000040))
        self.refuse("outside a file-backed writable", record=unit(CODE))
        with self.assertRaisesRegex(ValueError, "retail image"):
            with_empty_literals(fixture(), unit(), None)

    def test_the_contribution_must_be_one_reserved_byte(self):
        for change in (dict(size=2), dict(name=b".data"), dict(flags=0xc0300080), dict(flags=0xc0301040),
                       dict(flags=0x40301080), dict(extra=1)):
            with self.subTest(change=change):
                self.refuse("one byte of an uninitialized", fixture(**change))
        self.refuse("aligned", fixture(flags=0xc0001080))
        for change in (dict(value=1), dict(kind=0x20), dict(storage=3)):
            with self.subTest(change=change):
                self.refuse("start a data contribution", fixture(**change))
        self.refuse("no empty literal", fixture(raw=True))

    def test_other_symbols_are_left_alone(self):
        for symbol in ("??_C@_01A@?$AA@", "_empty", "??_C@_10A@?$AA?$AA@"):
            with self.subTest(symbol=symbol):
                self.refuse("no empty literal", fixture(symbol.encode()), unit(symbol=symbol))
        self.refuse("start a data contribution", fixture(b"??_C@_00A"), unit(symbol="??_C@_00A"))

    def test_the_reference_must_be_the_address_itself(self):
        self.refuse("own absolute address", fixture(addend=1))
        self.refuse("own absolute address", fixture(mode=0x14))

    def test_records(self):
        for record in (unit(coff_empty_literals=1), unit(rebuilt_symbol=None), unit(link_bindings=None),
                       unit(ltcg_link={}), unit(coff_unwind_section=True)):
            with self.subTest(record=record):
                self.refuse("need a named function", record=record)
        self.refuse("missing link address", record=unit(symbol="??_C@_00B@"))
        self.refuse("one complete COFF function", record=unit(rebuilt_symbol="_other"))


if __name__ == "__main__":
    unittest.main()
