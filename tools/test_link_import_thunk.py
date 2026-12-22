"""Import thunks: the record, the source's object, the module-definition files, the build and the linked image."""
from pathlib import Path
import struct
import tempfile
import unittest

from link_import_thunk import link_import_thunk, parse_definition, place_import_thunk

BASE, IDATA = 0x10000000, 0x2000
IMP = "__imp_"


def pe(entries, thunks=(), base=BASE, data=False):
    """An image that imports entries, {module: [name or ordinal]}, with a jump through each slot in thunks.

    Returns the image and {(module, name): slot}. With data, the jumps stand in a section without code."""
    block, slots = bytearray(20 * (len(entries) + 1)), {}
    for k, (module, names) in enumerate(entries.items()):
        text = IDATA + len(block)
        block += module.encode() + b"\0"
        values = []
        for name in names:
            if isinstance(name, int):
                values.append(name | 1 << 31)
            else:
                values.append(IDATA + len(block))
                block += b"\0\0" + name.encode() + b"\0"
        table = struct.pack(f"<{len(values) + 1}I", *values, 0)
        block += bytes(-len(block) % 4)
        lookup, address = IDATA + len(block), IDATA + len(block) + len(table)
        block += table * 2
        struct.pack_into("<5I", block, 20 * k, lookup, 0, 0, text, address)
        for n, name in enumerate(names):
            slots.setdefault((module, name), base + address + 4 * n)
    code = b"\xc3".join(b"\xff\x25" + struct.pack("<I", slots[t]) for t in thunks).ljust(0x200, b"\xcc")
    result = bytearray(0x200)
    result[:2], result[0x40:0x44] = b"MZ", b"PE\0\0"
    struct.pack_into("<I", result, 0x3c, 0x40)
    struct.pack_into("<HHIIIHH", result, 0x44, 0x14c, 2, 0, 0, 0, 0xe0, 0x102)
    struct.pack_into("<H", result, 0x58, 0x10b)
    struct.pack_into("<I", result, 0x58 + 28, base)
    struct.pack_into("<II", result, 0x58 + 104, IDATA, 20 * (len(entries) + 1))
    for k, (body, flags) in enumerate(((code, 0x40000040 if data else 0x60000020), (block, 0xc0000040))):
        struct.pack_into("<8sIIIIIIHHI", result, 0x138 + 40 * k, b".s", len(body), 0x1000 * (k + 1), len(body), len(result),
                         0, 0, 0, 0, flags)
        result += body
        result += bytes(-len(result) % 0x200)
    return bytes(result), slots


def coff(*symbols, relocations=((1, 0, 0x14),)):
    """An object whose one section, call <symbol>, refers to the given undefined externals."""
    code, at = b"\xe8" + bytes(4) + b"\xc3" * 11, 60
    relocs = b"".join(struct.pack("<IIH", *ref) for ref in relocations)
    header = struct.pack("<8sIIIIIIHHI", b".text", 0, 0, len(code), at, at + len(code), 0, len(relocations), 0, 0x60500020)
    strings, table = bytearray(4), b""
    for name in symbols:
        name, section, storage = name if isinstance(name, tuple) else (name, 0, 2)
        table += struct.pack("<IIIhHBB", 0, len(strings), 0, section, 0x20, storage, 0)
        strings += name.encode() + b"\0"
    struct.pack_into("<I", strings, 0, len(strings))
    return (struct.pack("<HHIIIHH", 0x14c, 1, 0, at + len(code) + len(relocs), len(symbols), 0, 0) + header + code + relocs
            + table + bytes(strings))


def unit(symbol="_free", module="MSVCR70.dll", name="free", va=0, **change):
    spec = {"definitions": ["src/a.def"], "module": module, "import": name, **change.pop("spec", {})}
    return {"size": 6, "inputs": ["src/a.cpp", "src/a.def"], "rebuilt_symbol": symbol, "import_thunk": spec,
            "link_bindings": {IMP + symbol: {"va": va, "basis": "fixture"}}, **change}


OURS = {"MSVCR70.dll": ["free", "exit"], "WS2_32.dll": [19]}
RETAIL = {"KERNEL32.dll": ["free", 19], "MSVCR70.dll": ["_onexit", "exit", "free"], "ws2_32.DLL": [3, 19]}


class PlaceTests(unittest.TestCase):
    def setUp(self):
        self.image, _ = pe(OURS, [("MSVCR70.dll", "free"), ("WS2_32.dll", 19)])
        self.retail, self.slots = pe(RETAIL, base=0x10900000)

    def refuse(self, error, record, image=None, retail=None):
        with self.assertRaisesRegex(ValueError, error):
            place_import_thunk(image or self.image, record, retail or self.retail)

    def test_the_slot_comes_from_retails_import_directory(self):
        for record, key in ((unit(), ("MSVCR70.dll", "free")), (unit("_send@16", "WS2_32.dll", 19), ("ws2_32.DLL", 19))):
            slot = self.slots[key]
            record["link_bindings"][IMP + record["rebuilt_symbol"]]["va"] = slot
            with self.subTest(key=key):
                self.assertEqual(place_import_thunk(self.image, record, self.retail), b"\xff\x25" + struct.pack("<I", slot))

    def test_another_slot_is_refused(self):
        for key in (("MSVCR70.dll", "exit"), ("KERNEL32.dll", "free")):
            self.refuse("differs from retail's import directory", unit(va=self.slots[key]))

    def test_retail_must_have_the_import_once(self):
        slot = self.slots["MSVCR70.dll", "free"]
        for entries, count in (({"MSVCR70.dll": ["exit"]}, 0), ({"MSVCRT.dll": ["free"]}, 0), ({"MSVCR70.dll": ["free"] * 2}, 2)):
            with self.subTest(entries=entries):
                self.refuse(f"retail binds free of MSVCR70.dll to {count}", unit(va=slot), retail=pe(entries)[0])

    def test_the_linker_must_have_written_one_jump(self):
        record = unit(va=self.slots["MSVCR70.dll", "free"])
        jump = ("MSVCR70.dll", "free")
        for thunks, options, count in (((), {}, 0), ((("MSVCR70.dll", "exit"),), {}, 0), ((jump, jump), {}, 2),
                                       ((jump,), dict(data=True), 0)):
            with self.subTest(thunks=thunks, options=options):
                self.refuse(f"holds {count} import thunks", record, pe(OURS, thunks, **options)[0])
        self.refuse("linked image binds", record, pe({"MSVCR70.dll": ["exit"]})[0])

    def test_images_without_the_directory(self):
        image = bytearray(self.image)
        struct.pack_into("<II", image, 0x58 + 104, 0, 0)
        self.refuse("no import directory", unit(), bytes(image))
        with self.assertRaisesRegex(ValueError, "retail image"):
            place_import_thunk(self.image, unit(), None)

    def test_records(self):
        for record in (unit(size=5), unit(symbol="_exit"), unit(name="fre"), unit(module="MSVCR70"), unit(coff_alignment=16),
                       unit(ltcg_link={}), unit(rebuilt_offset=0), unit("_send@16", name=0), unit("_send@16", name=True),
                       unit(spec={"definitions": []}), unit(spec={"definitions": ["src/b.def"]}), unit(spec={"other": 1}),
                       unit(spec={"definitions": ["src/a.cpp"]}), unit(spec={"stubs": ["_free"]}), unit(spec={"stubs": ["_a", "_a"]}),
                       unit(spec={"stubs": [IMP + "_free"]}), unit(link_bindings={}), unit(link_bindings={"_free": {"va": 1, "basis": "x"}}),
                       unit(link_bindings={IMP + "_free": {"va": 1, "basis": " "}}), unit("_free@", name="free"), unit("free", name="free")):
            with self.subTest(record=record):
                with self.assertRaises(ValueError):
                    place_import_thunk(self.image, record, self.retail)


class DefinitionTests(unittest.TestCase):
    def test_entries(self):
        text = "; note\nLIBRARY A.dll\nEXPORTS\n  free ; one\n\n  send@16 @19 NONAME\n  ?f@@YAXXZ\n"
        self.assertEqual(parse_definition(text), ("A.dll", {"free": None, "send@16": 19, "?f@@YAXXZ": None}))

    def test_other_statements_are_refused(self):
        for text in ("", "LIBRARY A.dll\nEXPORTS\n", "EXPORTS\nfree\nexit\n", "LIBRARY A.dll\nHEAPSIZE 1\nfree\n",
                     "LIBRARY A.dll\nEXPORTS\nfree=exit\n", "LIBRARY A.dll\nEXPORTS\nfree\nfree\n",
                     "LIBRARY A.dll\nEXPORTS\nfree @1\n", "LIBRARY A.dll\nEXPORTS\nfree @0 NONAME\n",
                     "LIBRARY A.dll\nEXPORTS\na @1 NONAME\nb @1 NONAME\n", "LIBRARY A.dll\nEXPORTS\nfree DATA\n"):
            with self.subTest(text=text):
                with self.assertRaises(ValueError):
                    parse_definition(text)


class BuildTests(unittest.TestCase):
    def build(self, obj, record, definition="LIBRARY MSVCR70.dll\nEXPORTS\n free\n exit\n"):
        """Run the build with a tool runner that only keeps the commands."""
        commands = []
        with tempfile.TemporaryDirectory() as tmp:
            folder = Path(tmp)
            (folder / "src").mkdir()
            (folder / "src/a.def").write_text(definition)
            (folder / "a.obj").write_bytes(obj)
            link_import_thunk(record, folder / "a.obj", "LINK.EXE", folder, commands.append)
            stubs = [path.name for path in sorted(folder.glob("a_*.obj"))]
        return commands, stubs

    def refuse(self, error, *arguments):
        with self.assertRaisesRegex(ValueError, error):
            self.build(*arguments)

    def test_a_library_is_made_and_the_object_linked_with_it(self):
        (library, link), stubs = self.build(coff("_free"), unit())
        self.assertEqual((library[1], link[1:4], stubs), ("/LIB", ["/nologo", "/DLL", "/NOENTRY"], []))
        self.assertEqual([Path(link[-2]).name, Path(link[-1]).name], ["a.obj", "a_import0.lib"])
        self.assertIn("/NODEFAULTLIB", link)

    def test_undecorated_stdcall_exports_get_a_defining_object(self):
        definition = "LIBRARY DDRAW.dll\nEXPORTS\n DirectDrawCreate\n"
        record = unit("_DirectDrawCreate@12", "DDRAW.dll", "DirectDrawCreate")
        commands, stubs = self.build(coff("_DirectDrawCreate@12"), record, definition)
        self.assertEqual((Path(commands[0][-1]).name, stubs), ("a_import0.obj", ["a_import0.obj"]))
        self.refuse("two argument sizes", coff("_DirectDrawCreate@12", "_DirectDrawCreate@8"), record, definition)

    def test_stubs(self):
        both = ((1, 0, 0x14), (6, 1, 6))
        self.assertEqual(self.build(coff("_free", "__fltused", relocations=both), unit())[1], ["a_stubs.obj"])
        self.assertEqual(self.build(coff("_free", "_GData", relocations=both), unit(spec={"stubs": ["_GData"]}))[1], ["a_stubs.obj"])
        self.refuse("no external of the source", coff("_free"), unit(spec={"stubs": ["_GData"]}))
        self.refuse("stubs define _exit", coff("_free", "_exit", relocations=both), unit(spec={"stubs": ["_exit"]}))

    def test_the_source_must_call_the_function_itself(self):
        for obj in (coff("_exit"), coff("_free", relocations=()), coff("_exit", "_free"), coff(("_free", 1, 2)), coff(("_free", 0, 3)),
                    coff("_free", relocations=((1, 0, 7),))):
            self.refuse("does not refer to _free", obj, unit())
        self.refuse("dllimport", coff(IMP + "_free"), unit())
        self.refuse("dllimport", coff("_free", IMP + "_free"), unit())

    def test_the_definition_must_hold_the_import(self):
        self.refuse("do not import free", coff("_free"), unit(), "LIBRARY MSVCRT.dll\nEXPORTS\n free\n")
        self.refuse("do not import free", coff("_free"), unit(), "LIBRARY MSVCR70.dll\nEXPORTS\n exit\n")
        send = unit("_send@16", "WS2_32.dll", 19)
        self.build(coff("_send@16"), send, "LIBRARY WS2_32.dll\nEXPORTS\n send@16 @19 NONAME\n")
        self.refuse("do not import 19", coff("_send@16"), send, "LIBRARY WS2_32.dll\nEXPORTS\n send@16 @20 NONAME\n")
        self.refuse("do not import 19", coff("_send@16"), send, "LIBRARY WS2_32.dll\nEXPORTS\n send@16\n")


if __name__ == "__main__":
    unittest.main()
