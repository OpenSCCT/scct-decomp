"""VC6 toolsets print one banner whatever back end they hold; their identity names the back end."""
import hashlib
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "pc"))
import verify_build

BANNER = "Microsoft (R) 32-bit C/C++ Optimizing Compiler Version {} for 80x86\n"


class CompilerIdentityTests(unittest.TestCase):
    def identity(self, version, backend=b"processor pack"):
        with tempfile.TemporaryDirectory() as folder:
            if backend is not None:
                (Path(folder) / "c2.dll").write_bytes(backend)
            printed = subprocess.CompletedProcess([], 0, stdout="", stderr=BANNER.format(version))
            with (mock.patch.object(verify_build.subprocess, "run", return_value=printed),
                  mock.patch.object(verify_build, "VC6_PROCESSOR_PACK_C2_SHA256",
                                    hashlib.sha256(b"processor pack").hexdigest())):
                return verify_build.compiler_identity(str(Path(folder) / "cl.exe"), {})

    def test_the_recorded_back_end_keeps_the_recorded_name(self):
        self.assertEqual(self.identity("12.00.8804"), "Microsoft C/C++ 12.00.8804 for x86")

    def test_another_back_end_is_named_by_its_hash(self):
        plain = self.identity("12.00.8804", b"plain")
        self.assertEqual(plain, "Microsoft C/C++ 12.00.8804 for x86 with C2.DLL " + hashlib.sha256(b"plain").hexdigest())
        self.assertNotEqual(plain, self.identity("12.00.8804", b"other"))
        self.assertFalse(verify_build.reports_includes(plain))

    def test_a_vc6_driver_without_its_back_end_is_refused(self):
        with self.assertRaises(OSError):
            self.identity("12.00.8804", None)

    def test_later_compilers_keep_their_names(self):
        self.assertEqual(self.identity("13.10.3052", None), "Microsoft C/C++ 13.10.3052 for x86")


if __name__ == "__main__":
    unittest.main()
