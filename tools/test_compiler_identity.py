"""VC6 toolsets print one banner whatever back end they hold; their identity names the back end.

The VC5 toolset is a folder of six files, which its identity checks one by one."""
import contextlib
import hashlib
import io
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


class Vc5IdentityTests(unittest.TestCase):
    """A folder of stand-in files, whose hashes replace the recorded ones."""

    def setUp(self):
        folder = tempfile.TemporaryDirectory()
        self.addCleanup(folder.cleanup)
        self.folder = Path(folder.name)
        for name in verify_build.VC5_SP3_FILES:
            (self.folder / name).write_bytes(name.encode())
        hashes = {name: hashlib.sha256(name.encode()).hexdigest() for name in verify_build.VC5_SP3_FILES}
        for patch in (mock.patch.object(verify_build, "VC5_SP3_FILES", hashes),
                      mock.patch.object(verify_build.subprocess, "run", side_effect=AssertionError("ran a tool"))):
            patch.start()
            self.addCleanup(patch.stop)

    def identity(self, name="cl.exe"):
        return verify_build.compiler_identity(str(self.folder / name), {})

    def test_the_six_recorded_files_are_visual_c_5(self):
        self.assertEqual(self.identity(), "Microsoft C/C++ 11.00.7303 for x86 (Visual C++ 5.0 SP3)")
        self.assertFalse(verify_build.reports_includes(self.identity()))

    def test_any_other_file_in_place_of_a_recorded_one_is_refused(self):
        for name in verify_build.VC5_SP3_FILES:
            with self.subTest(name):
                (self.folder / name).write_bytes(b"another build")
                with self.assertRaisesRegex(ValueError, "is not the file recorded"):
                    self.identity()
                (self.folder / name).write_bytes(name.encode())

    def test_a_missing_pass_is_refused(self):
        # cl.exe would look for the pass on PATH.
        for name in ("c1.dll", "c1xx.dll", "mspdb50.dll"):
            with self.subTest(name):
                (self.folder / name).unlink()
                with self.assertRaisesRegex(ValueError, "missing or extra: " + name):
                    self.identity()
                (self.folder / name).write_bytes(name.encode())

    def test_an_additional_file_is_refused(self):
        (self.folder / "msvcrt.dll").write_bytes(b"")
        with self.assertRaisesRegex(ValueError, "missing or extra: msvcrt.dll"):
            self.identity()

    def test_another_program_of_the_folder_is_refused(self):
        with self.assertRaisesRegex(ValueError, "expected cl.exe"):
            self.identity("c2.exe")

    def test_a_vc6_back_end_beside_c2_exe_is_not_visual_c_5(self):
        # cl.exe prefers C2.DLL, so the folder is a VC6 one and its banner and back end name it.
        (self.folder / "c2.dll").write_bytes(b"plain")
        printed = subprocess.CompletedProcess([], 0, stdout="", stderr=BANNER.format("12.00.8804"))
        with mock.patch.object(verify_build.subprocess, "run", return_value=printed):
            self.assertEqual(self.identity(), "Microsoft C/C++ 12.00.8804 for x86 with C2.DLL "
                             + hashlib.sha256(b"plain").hexdigest())


class Vc5UnitTests(unittest.TestCase):
    def unit(self, toolchain):
        return dict(id="a", offset=0, size=1, rebuilt_symbol="_a", inputs=[], toolchain=toolchain, match={},
                    build_command="cl /nologo /O2 /c /Folocal/a.obj src/a.cpp")

    def test_only_a_visual_c_5_compile_gets_its_version_macros(self):
        for toolchain, extra in ((verify_build.VC5_SP3, ["/D_MSC_VER=1100", "/U_MSC_FULL_VER"]),
                                 ("Microsoft C/C++ 12.00.8804 for x86", [])):
            with self.subTest(toolchain), tempfile.TemporaryDirectory() as folder:
                folder = Path(folder).resolve()
                commands = []

                def compiled(command, streams, **options):
                    commands.append(command)
                    (folder / "local" / "a.obj").write_bytes(b"")

                with mock.patch.object(verify_build, "run_tool", compiled):
                    verify_build.compile_unit(self.unit(toolchain), "cl.exe", {}, folder, [])
                self.assertEqual(commands, [["cl.exe", *extra, "/nologo", "/O2", "/c", "/Folocal/a.obj", "src/a.cpp"]])

    def test_a_switch_that_names_another_pass_is_refused(self):
        for switch in ("/B2other/c2.dll", "-B2other/c2.dll", "/B2 other/c2.dll", "/B1other/c1xx.dll",
                       "/Bxother/c1xx.dll", "@options.rsp"):
            for toolchain in (verify_build.VC5_SP3, "Microsoft C/C++ 12.00.8804 for x86"):
                with self.subTest(switch, toolchain=toolchain), tempfile.TemporaryDirectory() as folder:
                    unit = self.unit(toolchain)
                    unit["build_command"] = unit["build_command"].replace("/O2", "/O2 " + switch)
                    with (mock.patch.object(verify_build, "run_tool", side_effect=AssertionError("ran a tool")),
                          self.assertRaisesRegex(ValueError, "can replace the passes")):
                        verify_build.compile_unit(unit, "cl.exe", {}, Path(folder).resolve(), [])

    def gate(self, *options):
        """Run the gate over one VC5 unit in each target, with a VC6 toolset only."""
        def target(manifest):
            return dict(id=manifest.stem, file="game", units=[self.unit(verify_build.VC5_SP3)])

        output = io.StringIO()
        with (mock.patch.multiple(verify_build, load_target=target, verify=mock.Mock(return_value=b""),
                                  summary=mock.Mock(return_value={"total_bytes": 1}),
                                  compiler_identity=mock.Mock(return_value="Microsoft C/C++ 12.00.8804 for x86")),
              mock.patch.object(sys, "argv", ["verify_build.py", "game", "--cl", sys.executable, *options]),
              contextlib.redirect_stdout(output)):
            verify_build.main()
        return output.getvalue()

    def test_a_visual_c_5_unit_is_skipped_without_its_toolset(self):
        output = self.gate("--skip-unavailable")
        self.assertIn(f"SKIP steam-252084-versus: 1 units need {verify_build.VC5_SP3}\n", output)
        self.assertNotIn("PASS", output)

    def test_the_complete_gate_asks_for_the_toolset(self):
        with self.assertRaisesRegex(ValueError, "a: pass --cl for Microsoft C/C\\+\\+ 11.00.7303"):
            self.gate()


if __name__ == "__main__":
    unittest.main()
