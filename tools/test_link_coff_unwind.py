"""Unwind sections of VC6 and VC7.0 objects, on a synthetic object and a synthetic retail image."""
import struct
import unittest
from unittest import mock

import link_coff_unwind
from link_coff_unwind import link_unwind_section
from link_x86 import link_function

ADDRESS, INFO, UMAP, TMAP = 0x401000, 0x5000, 0x5100, 0x5200
NAMES = "__ehhandler$_unit"
# lea ecx, [ebp-4]; jmp ~A   (twice); then the stub: mov eax, FuncInfo; jmp ___CxxFrameHandler
FUNCLETS = b"\x8d\x4d\xfc\xe9" + bytes(4) + b"\x8d\x4d\xf8\xe9" + bytes(4)
STUB = b"\xb8" + bytes(4) + b"\xe9" + bytes(4)


def fixture(magic=0x19930520, states=((-1, 0), (0, 8), (0, None)), tries=((0, 0, 1, 1),), push=b"\x68", section=b".text$x",
            handler=b"___CxxFrameHandler", action_section=2, funclets=FUNCLETS, tables=b".xdata$x", storage=6, extra=()):
    """Section 1 is _unit, 2 its unwind section, 3 its unwind map, try map and FuncInfo in that order."""
    umap = b"".join(struct.pack("<iI", to, 0) for to, _ in states)
    tmap = b"".join(struct.pack("<iiiiI", *row, 0) for row in tries)
    info = len(umap) + len(tmap)
    xdata = umap + tmap + struct.pack("<7I", magic, len(states), 0, len(tries), 0, 0, 0)
    n = len(funclets)
    symbols = [(b"_unit", 0, 1, 0x20, 2), (b"$L9", n, 2, 0, storage), (b"$T8", info, 3, 0, 3), (handler, 0, 0, 0x20, 2),
               (b"??1A", 0, 0, 0x20, 2), (b"$L1", 0, action_section, 0, 6), (b"$L2", 8, action_section, 0, 6),
               (b"$T3", 0, 3, 0, 3), (b"$T4", len(umap), 3, 0, 3), *extra]
    bodies = [push + bytes(4) + b"\xc3", funclets + STUB, xdata]
    relocs = [[(1, 1, 6)],
              [(at, 4, 0x14) for at in range(4, n, 8)] + [(n + 1, 2, 6), (n + 6, 3, 0x14)],
              [(8 * k + 4, 5 + action // 8, 6) for k, (_, action) in enumerate(states) if action is not None]
              + [(len(umap) + 20 * k + 16, 0, 6) for k in range(len(tries))]
              + [(info + 8, 7, 6)] * bool(states) + [(info + 16, 8, 6)] * bool(tries)]
    at, headers, data = 20 + 40 * 3, b"", b""
    for name, body, refs, flags in zip((b".text", section, tables), bodies, relocs, (0x60000020, 0x60501020, 0x40000040)):
        headers += struct.pack("<8sIIIIIIHHI", name, 0, 0, len(body), at, at + len(body), 0, len(refs), 0, flags)
        data += body + b"".join(struct.pack("<IIH", *ref) for ref in refs)
        at += len(body) + 10 * len(refs)
    strings, entries = bytearray(4), b""
    for name, value, number, kind, cls in symbols:
        entries += struct.pack("<IIIhHBB", 0, len(strings), value, number, kind, cls, 0)
        strings += name + b"\0"
    struct.pack_into("<I", strings, 0, len(strings))
    return struct.pack("<HHIIIHH", 0x14c, 3, 0, at, len(symbols), 0, 0) + headers + data + entries + bytes(strings)


def retail(info=(0x19930520, 3, UMAP, 1, TMAP, 0, 0), umap=((-1, ADDRESS), (0, ADDRESS + 8), (0, 0)), tries=((0, 0, 1, 1),)):
    memory = {INFO: struct.pack("<7I", *info), UMAP: b"".join(struct.pack("<iI", *row) for row in umap),
              TMAP: b"".join(struct.pack("<iiiiI", *row, 0x402000) for row in tries)}

    def read(_, address, size):
        for base, data in memory.items():
            if base <= address and address + size <= base + len(data):
                return data[address - base:address - base + size]
        raise ValueError("bytes lie outside a file-backed PE section")
    return read


def unit(**extra):
    return {"coff_unwind_section": True, "rebuilt_symbol": NAMES, "link_bindings": {
        "$T8": {"va": INFO, "basis": "fixture"}, "___CxxFrameHandler": {"va": 0x403000, "basis": "fixture"},
        "??1A": {"va": 0x404000, "basis": "fixture"}}, **extra}


class UnwindSectionTests(unittest.TestCase):
    def link(self, obj=None, record=None, **image):
        with mock.patch.object(link_coff_unwind, "file_pe_data", retail(**image)):
            return link_unwind_section(obj or fixture(), record or unit(), ADDRESS, b"image")

    def refuse(self, error, obj=None, record=None, **image):
        with self.assertRaisesRegex(ValueError, error):
            self.link(obj, record, **image)

    def test_the_whole_section_is_linked(self):
        expected = b""
        for start, slot in ((0, 0xfc), (8, 0xf8)):
            expected += b"\x8d\x4d" + bytes([slot]) + b"\xe9" + struct.pack("<i", 0x404000 - (ADDRESS + start + 8))
        expected += b"\xb8" + struct.pack("<I", INFO) + b"\xe9" + struct.pack("<i", 0x403000 - (ADDRESS + 26))
        self.assertEqual(self.link(), expected)

    def test_a_stub_without_funclets(self):
        record = unit()
        del record["link_bindings"]["??1A"]
        obj = fixture(funclets=b"", states=())
        self.assertEqual(self.link(obj, record, info=(0x19930520, 0, 0, 1, TMAP, 0, 0)),
                         b"\xb8" + struct.pack("<I", INFO) + b"\xe9" + struct.pack("<i", 0x403000 - (ADDRESS + 10)))

    def test_the_plain_linker_does_not_know_the_section(self):
        with self.assertRaises(ValueError):
            link_function(fixture(), NAMES, 26, ADDRESS, unit()["link_bindings"])

    def test_the_section_must_belong_to_the_function(self):
        self.refuse("own|install one", fixture(push=b"\xb8"))
        self.refuse("own|install one", fixture(section=b".text$y"))
        self.refuse("own|install one", fixture(storage=3))
        self.refuse("one complete COFF function", record=unit(rebuilt_symbol="__ehhandler$_other"))
        self.refuse("holds a named function", fixture(extra=((b"_two", 0, 2, 0x20, 2),)))
        self.refuse("C\\+\\+ frame handler", fixture(handler=b"__except_handler3"))

    def test_the_func_info_must_equal_retail(self):
        self.refuse("FuncInfo record", fixture(tables=b".rdata"))
        self.refuse("FuncInfo differs", fixture(magic=0x19930521), info=(0x19930521, 3, UMAP, 1, TMAP, 0, 0))
        for info in ((0x19930521, 3, UMAP, 1, TMAP, 0, 0), (0x19930520, 2, UMAP, 1, TMAP, 0, 0),
                     (0x19930520, 3, UMAP, 2, TMAP, 0, 0), (0x19930520, 3, UMAP, 1, TMAP, 1, 0)):
            with self.subTest(info=info):
                self.refuse("FuncInfo differs", info=info)
        self.refuse("table is missing", fixture(tries=()), info=(0x19930520, 3, UMAP, 0, TMAP, 0, 0))

    def test_every_unwind_action_is_followed(self):
        for umap, error in ((((-1, ADDRESS + 8), (0, ADDRESS), (0, 0)), "action differs"),
                            (((-1, ADDRESS), (0, ADDRESS + 8), (0, ADDRESS)), "action differs"),
                            (((-1, 0), (0, ADDRESS + 8), (0, 0)), "action differs"),
                            (((-1, ADDRESS), (1, ADDRESS + 8), (0, 0)), "table differs")):
            with self.subTest(umap=umap):
                self.refuse(error, umap=umap)
        self.refuse("outside the unwind section", fixture(action_section=1))
        self.refuse("table differs", tries=((0, 1, 1, 1),))
        self.refuse("table differs", tries=((0, 0, 1, 2),))

    def test_malformed_objects(self):
        obj, stub = bytearray(fixture()), len(FUNCLETS)
        header = 20 + 40                                    # the unwind section
        start, relocs = (struct.unpack_from("<I", obj, header + at)[0] for at in (20, 24))
        for at, kind, error in ((2, 0x14, "lacks its relocations"), (3, 6, "lacks its relocations")):
            changed = bytearray(obj)
            struct.pack_into("<H", changed, relocs + 10 * at + 8, kind)
            with self.subTest(at=at):
                self.refuse(error, bytes(changed))
        changed = bytearray(obj)
        struct.pack_into("<I", changed, relocs + 10, 4)     # two relocations of one field
        self.refuse("repeated relocation", bytes(changed))
        changed = bytearray(obj)
        struct.pack_into("<I", changed, relocs + 24, 3)     # the stub loads an undefined symbol
        self.refuse("FuncInfo record", bytes(changed), unit(link_bindings={
            **unit()["link_bindings"], "___CxxFrameHandler": {"va": INFO, "basis": "fixture"}}))
        changed = bytearray(obj)
        changed[start + stub + 1] = 4                       # an addend on the FuncInfo operand
        self.refuse("missing link address", bytes(changed))
        tables = struct.unpack_from("<I", obj, 20 + 80 + 20)[0]
        changed = bytearray(obj)
        changed[tables + 8 * 2 + 4] = 1                     # an action without a relocation
        self.refuse("lacks its relocation", bytes(changed))
        table_relocs = struct.unpack_from("<I", obj, 20 + 80 + 24)[0]
        changed = bytearray(obj)
        struct.pack_into("<I", changed, table_relocs + 4, 4)    # an action outside the object
        self.refuse("must refer to this object", bytes(changed))

    def test_records(self):
        for record in (unit(coff_unwind_section=1), unit(rebuilt_symbol="_unit"), unit(rebuilt_symbol="__ehhandler$"),
                       unit(link_bindings=None), unit(ltcg_link={}), unit(coff_alignment=16), unit(coff_code_labels=True)):
            with self.subTest(record=record):
                self.refuse("alone", record=record)
        with self.assertRaisesRegex(ValueError, "retail image"):
            link_unwind_section(fixture(), unit(), ADDRESS, None)
        record = unit()
        del record["link_bindings"]["$T8"]
        self.refuse("missing link address", record=record)


if __name__ == "__main__":
    unittest.main()
