"""Type descriptors on a synthetic COFF object and a synthetic retail image."""
import struct
import unittest

from link_coff_type_descriptor import with_type_descriptors
from link_x86 import link_function

BASE = 0x10000000
DESCRIPTOR, INFO, TABLE, LOCATOR = BASE + 0x3010, BASE + 0x3040, BASE + 0x2004, BASE + 0x2010


def fixture(name=b".?AVA@@\0", symbol=b"??_R0?AVA@@@8", flags=0xc0301040, target=b"??_7type_info@@6B@", spare=0,
            relocations=((0, 2),), storage=2, value=0):
    """_unit is push offset <symbol>; ret. The descriptor points to the target symbol."""
    bodies = [b"\x68" + bytes(4) + b"\xc3", struct.pack("<II", 0, spare) + name]
    relocs = [[(1, 1)], list(relocations)]
    at, headers, data = 20 + 40 * 2, b"", b""
    for body, refs, flag in zip(bodies, relocs, (0x60000020, flags)):
        headers += struct.pack("<8sIIIIIIHHI", b".x", 0, 0, len(body), at, at + len(body), 0, len(refs), 0, flag)
        data += body + b"".join(struct.pack("<IIH", *ref, 6) for ref in refs)
        at += len(body) + 10 * len(refs)
    strings, symbols = bytearray(4), b""
    for text, position, section, kind, cls in ((b"_unit", 0, 1, 0x20, 2), (symbol, value, 2, 0, storage), (target, 0, 0, 0, 2)):
        symbols += struct.pack("<IIIhHBB", 0, len(strings), position, section, kind, cls, 0)
        strings += text + b"\0"
    struct.pack_into("<I", strings, 0, len(strings))
    return struct.pack("<HHIIIHH", 0x14c, 2, 0, at, 3, 0, 0) + headers + data + symbols + bytes(strings)


def image(name=b".?AVA@@\0", spare=0, table=TABLE, info=INFO, info_table=TABLE, info_name=b".?AVtype_info@@\0",
          locator=(0, 0, 0), data_flags=0xc0000040):
    """A PE with code at RVA 1000h, the type_info table and locator at 2000h and descriptors at 3000h."""
    pe, header = 0x40, bytearray(0x200)
    header[:2] = b"MZ"
    struct.pack_into("<I", header, 0x3c, pe)
    header[pe:pe + 4] = b"PE\0\0"
    struct.pack_into("<HHIIIHH", header, pe + 4, 0x14c, 3, 0, 0, 0, 0xe0, 0x2102)
    struct.pack_into("<H", header, pe + 24, 0x10b)
    struct.pack_into("<I", header, pe + 24 + 28, BASE)
    for i, flags in enumerate((0x60000020, 0x40000040, data_flags)):
        struct.pack_into("<8sIIIIIIHHI", header, pe + 24 + 0xe0 + 40 * i, b".s", 0x200, 0x1000 * (i + 1), 0x200,
                         0x200 * (i + 1), 0, 0, 0, 0, flags)
    rdata, data = bytearray(0x200), bytearray(0x200)
    struct.pack_into("<II", rdata, TABLE - 4 - BASE - 0x2000, LOCATOR, BASE + 0x1000)
    struct.pack_into("<5I", rdata, LOCATOR - BASE - 0x2000, *locator, info, 0)
    for at, body in ((DESCRIPTOR, struct.pack("<II", table, spare) + name),
                     (INFO, struct.pack("<II", info_table, 0) + info_name)):
        data[at - BASE - 0x3000:at - BASE - 0x3000 + len(body)] = body
    return bytes(header) + b"\xc3" * 0x200 + bytes(rdata) + bytes(data)


def unit(symbol="??_R0?AVA@@@8", va=DESCRIPTOR, **extra):
    return {"coff_type_descriptors": True, "rebuilt_symbol": "_unit",
            "link_bindings": {symbol: {"va": va, "basis": "fixture"}}, **extra}


class TypeDescriptorTests(unittest.TestCase):
    def test_equal_descriptors_link_to_the_retail_address(self):
        for name, symbol in ((b".?AVA@@\0", "??_R0?AVA@@@8"), (b".?AUB@@\0", "??_R0?AUB@@@8"), (b".PAD\0", "??_R0PAD@8")):
            with self.subTest(symbol=symbol):
                record = unit(symbol)
                obj = with_type_descriptors(fixture(name, symbol.encode()), record, image(name))
                self.assertEqual(link_function(obj, "_unit", 6, BASE + 0x1000, record["link_bindings"]),
                                 b"\x68" + struct.pack("<I", DESCRIPTOR) + b"\xc3")

    def test_the_plain_linker_refuses_the_same_object(self):
        with self.assertRaises(ValueError):
            link_function(fixture(), "_unit", 6, BASE + 0x1000, unit()["link_bindings"],
                          read_constant=lambda *_: b"", read_writable_string=lambda *_: b"")

    def test_every_part_of_the_compiled_record_is_checked(self):
        for changes, error in (
                (dict(symbol=b"??_R0?AVB@@@8"), "missing link address"),
                (dict(name=b".?AVB@@\0"), "does not hold the name"),
                (dict(name=b".?AVA@@\0\0"), "does not hold the name"),
                (dict(spare=1), "does not hold the name"),
                (dict(flags=0x40301040), "writable data COMDAT"),
                (dict(flags=0xc0300040), "writable data COMDAT"),
                (dict(target=b"??_7other@@6B@"), "pointer to type_info"),
                (dict(relocations=()), "pointer to type_info"),
                (dict(relocations=((4, 2),)), "pointer to type_info"),
                (dict(relocations=((0, 2), (4, 2))), "pointer to type_info"),
                (dict(storage=3), "contribution of its own"),
                (dict(value=4), "contribution of its own")):
            with self.subTest(changes=changes), self.assertRaisesRegex(ValueError, error):
                with_type_descriptors(fixture(**changes), unit(), image())

    def test_every_part_of_the_retail_record_is_checked(self):
        for changes, error in (
                (dict(name=b".?AVB@@\0"), "differs from retail"),
                (dict(name=b".?AVA@@Z"), "differs from retail"),
                (dict(spare=1), "differs from retail"),
                (dict(data_flags=0x40000040), "writable data section"),
                (dict(table=TABLE + 4), "."),
                (dict(info=DESCRIPTOR), "does not belong to type_info"),
                (dict(info_table=TABLE + 4), "does not belong to type_info"),
                (dict(info_name=b".?AVbad_info@@\0"), "does not belong to type_info"),
                (dict(locator=(0, 4, 0)), "primary complete object locator")):
            with self.subTest(changes=changes), self.assertRaisesRegex(ValueError, error):
                with_type_descriptors(fixture(), unit(), image(**changes))
        with self.assertRaisesRegex(ValueError, "aligned"):
            with_type_descriptors(fixture(), unit(va=DESCRIPTOR + 1), image())
        with self.assertRaisesRegex(ValueError, "differs from retail"):
            with_type_descriptors(fixture(), unit(va=INFO), image())

    def test_records(self):
        for record in (unit(coff_type_descriptors=1), unit(link_bindings=None), unit(ltcg_link={}),
                       unit(rebuilt_storage_class=3), unit(rebuilt_symbol=None)):
            with self.subTest(record=record), self.assertRaises(ValueError):
                with_type_descriptors(fixture(), record, image())
        with self.assertRaisesRegex(ValueError, "retail image"):
            with_type_descriptors(fixture(), unit(), None)
        with self.assertRaisesRegex(ValueError, "one complete COFF function"):
            with_type_descriptors(fixture(), unit(rebuilt_symbol="_missing"), image())
        with self.assertRaisesRegex(ValueError, "no type descriptor"):
            with_type_descriptors(fixture(symbol=b"_other"), unit(), image())


if __name__ == "__main__":
    unittest.main()
