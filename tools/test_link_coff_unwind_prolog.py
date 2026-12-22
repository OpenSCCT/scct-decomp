"""Unwind sections behind __EH_prolog: the object of test_link_coff_unwind with the /O1 frame setup."""
import struct
import unittest
from unittest import mock

import link_coff_unwind
from link_coff_unwind_prolog import with_unwind_prolog
from test_link_coff_unwind import ADDRESS, fixture, retail, unit

SETUP = b"\xb8" + bytes(4) + b"\xe8" + bytes(4) + b"\xc3"


def prolog(setup=SETUP, callee=(b"__EH_prolog", 0, 0, 0x20, 2), relocs=((1, 1, 6), (6, 9, 0x14)), **options):
    """The fixture with setup as the body of _unit, placed at the end of the file."""
    obj = bytearray(fixture(extra=(callee,), **options))
    struct.pack_into("<II", obj, 20 + 16, len(setup), len(obj))
    struct.pack_into("<I", obj, 20 + 24, len(obj) + len(setup))
    struct.pack_into("<H", obj, 20 + 32, len(relocs))
    return bytes(obj) + setup + b"".join(struct.pack("<IIH", *ref) for ref in relocs)


def record(**extra):
    return unit(coff_unwind_prolog=True, **extra)


class UnwindPrologTests(unittest.TestCase):
    def refuse(self, error, obj=None, given=None):
        with self.assertRaisesRegex(ValueError, error):
            with_unwind_prolog(obj or prolog(), given or record())

    def test_the_section_links_as_behind_a_push(self):
        with mock.patch.object(link_coff_unwind, "file_pe_data", retail()):
            built = link_coff_unwind.link_unwind_section(with_unwind_prolog(prolog(), record()), record(), ADDRESS, b"image")
            self.assertEqual(built, link_coff_unwind.link_unwind_section(fixture(), unit(), ADDRESS, b"image"))
            with self.assertRaisesRegex(ValueError, "install one"):
                link_coff_unwind.link_unwind_section(prolog(), record(), ADDRESS, b"image")

    def test_only_the_opcode_of_the_function_changes(self):
        before, after = prolog(), with_unwind_prolog(prolog(), record())
        changed = [k for k in range(len(before)) if before[k] != after[k]]
        self.assertEqual((len(before), changed), (len(after), [struct.unpack_from("<I", before, 20 + 20)[0]]))
        self.assertEqual((before[changed[0]], after[changed[0]]), (0xb8, 0x68))

    def test_differences_from_retail_are_still_refused(self):
        with mock.patch.object(link_coff_unwind, "file_pe_data", retail(umap=((-1, ADDRESS + 8), (0, ADDRESS), (0, 0)))):
            with self.assertRaisesRegex(ValueError, "action differs"):
                link_coff_unwind.link_unwind_section(with_unwind_prolog(prolog(), record()), record(), ADDRESS, b"image")

    def test_the_frame_setup_must_be_complete(self):
        for change in (dict(setup=b"\xb9" + SETUP[1:]), dict(setup=SETUP[:5] + b"\xe9" + SETUP[6:]),
                       dict(setup=b"\xb8\4" + SETUP[2:]), dict(setup=SETUP[:6] + b"\4" + SETUP[7:]),
                       dict(relocs=((1, 1, 6),)), dict(relocs=((1, 1, 6), (6, 9, 6))), dict(relocs=((1, 1, 6), (6, 3, 0x14))),
                       dict(callee=(b"__EH_prolog2", 0, 0, 0x20, 2)),
                       dict(relocs=((1, 1, 0x14), (6, 9, 0x14))), dict(storage=3)):
            with self.subTest(change=change):
                self.refuse("one frame handler stub", prolog(**change))
        self.refuse("one frame handler stub", prolog(SETUP + SETUP, relocs=((1, 1, 6), (6, 9, 0x14), (12, 1, 6), (17, 9, 0x14))))
        self.refuse("pushes", prolog(SETUP + b"\x68" + bytes(4), relocs=((1, 1, 6), (6, 9, 0x14), (12, 1, 6))))
        self.refuse("one complete COFF function", prolog(callee=(b"__EH_prolog", 0, 1, 0x20, 3)))
        self.refuse("repeated relocation", prolog(relocs=((1, 1, 6), (1, 1, 6), (6, 9, 0x14))))

    def test_records(self):
        self.refuse("belongs to a COFF unwind section", given={**record(), "coff_unwind_prolog": 1})
        alone = record()
        del alone["coff_unwind_section"]
        self.refuse("belongs to a COFF unwind section", given=alone)
        self.refuse("alone", given=record(ltcg_link={}))
        self.refuse("one complete COFF function", given=record(rebuilt_symbol="__ehhandler$_other"))


if __name__ == "__main__":
    unittest.main()
