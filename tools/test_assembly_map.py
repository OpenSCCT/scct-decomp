"""Assembly routines and listed library functions leave a target's total and never take counted code with them."""

from pathlib import Path
import tempfile
import unittest

import assembly_map
from bytematch import build_report
from progress import inputs_digest, summary
from test_progress import pe, target


class LoadTests(unittest.TestCase):
    def load(self, body, sha="ab"):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "map.tsv"
            path.write_text(f"# Image SHA-256 ab\n{body}")
            return assembly_map.load(path, sha)

    def test_a_routine_can_have_several_intervals(self):
        self.assertEqual(self.load("40-48,30-38\tcopy\tMMX copy loops\n"),
                         [(0x30, 0x38, "copy", "MMX copy loops"), (0x40, 0x48, "copy", "MMX copy loops")])

    def test_invalid_maps_are_refused(self):
        for body in ("40-48\tcopy\n", "40-48\tcopy\t \n", "48-40\tcopy\tx\n", "40\tcopy\tx\n",
                     "40-48\ta\tx\n44-50\tb\tx\n"):
            with self.subTest(body=body), self.assertRaises(ValueError):
                self.load(body)
        with self.assertRaisesRegex(ValueError, "another image"):
            self.load("40-48\tcopy\tx\n", sha="cd")


class TotalTests(unittest.TestCase):
    def test_totals_and_the_drawn_map(self):
        with tempfile.TemporaryDirectory() as tmp:
            folder = Path(tmp) / "pc"
            for name in ("src", "assembly_maps", "function_maps"):
                (folder / name).mkdir(parents=True)
            (folder / "src/f.c").write_text("int f(void) { return 0; }\n")
            (folder / "basis.md").write_text("Synthetic compiler evidence.\n")
            item = target(pe())                                    # 100 bytes of code at 0x400
            sha = item["image"]["sha256"]

            def unit(name, offset, size, **more):
                made = dict(id=name, offset=offset, size=size, rebuilt_offset=0, inputs=["src/f.c"],
                            toolchain="synthetic", build_command="synthetic /O2", **more)
                made["match"] = dict(bytes_sha256="11" * 32, inputs_sha256=inputs_digest(folder, made, sha))
                return made
            evidence = dict(recipe_evidence=dict(compiler="synthetic", flags=["/O2"], basis="basis.md"))
            item["units"] = [unit("f", 0x400, 10, **evidence), unit("copy", 0x410, 8)]
            (folder / "function_maps/synthetic.txt").write_text(f"# Image SHA-256 {sha}\n410 410-418\n420 420-430\n")
            before = summary(folder, item)
            self.assertNotIn("assembly_bytes", before)
            self.assertEqual((before["total_bytes"], before["candidate_bytes"]), (100, 8))

            # One routine that a unit rebuilds, one that nothing rebuilds.
            path = folder / "assembly_maps/synthetic.tsv"
            path.write_text(f"# Image SHA-256 {sha}\n410-418\tcopy\tMMX\n420-430\t-\tSSE\n")
            result = summary(folder, item)
            self.assertEqual((result["total_bytes"], result["assembly_bytes"], result["percent"]), (76, 24, 13.157895))
            self.assertEqual((result["candidate_bytes"], result["candidate_units"]), (0, 0))
            report = build_report(folder, item)
            self.assertEqual(report["measures"]["total_code"], "76")
            self.assertEqual(sum(int(u["measures"]["total_code"]) for u in report["units"]), 76)

            # A counted unit takes its bytes back.
            item["units"][1] = unit("copy", 0x410, 8, **evidence)
            result = summary(folder, item)
            self.assertEqual((result["total_bytes"], result["assembly_bytes"], result["matched_bytes"]), (84, 16, 18))
            self.assertEqual(build_report(folder, item)["measures"]["total_code"], "84")

            path.write_text(f"# Image SHA-256 {sha}\n7fc-800\tcopy\tMMX\n")
            with self.assertRaisesRegex(ValueError, "assembly routine outside"):
                summary(folder, item)

    def test_library_functions_leave_the_total_under_their_own_field(self):
        with tempfile.TemporaryDirectory() as tmp:
            folder = Path(tmp) / "pc"
            for name in ("src", "assembly_maps", "library_maps", "function_maps"):
                (folder / name).mkdir(parents=True)
            (folder / "src/f.c").write_text("int f(void) { return 0; }\n")
            (folder / "basis.md").write_text("Synthetic compiler evidence.\n")
            item = target(pe())                                    # 100 bytes of code at 0x400
            sha = item["image"]["sha256"]

            def unit(name, offset, size, **more):
                made = dict(id=name, offset=offset, size=size, rebuilt_offset=0, inputs=["src/f.c"],
                            toolchain="synthetic", build_command="synthetic /O2", **more)
                made["match"] = dict(bytes_sha256="11" * 32, inputs_sha256=inputs_digest(folder, made, sha))
                return made
            evidence = dict(recipe_evidence=dict(compiler="synthetic", flags=["/O2"], basis="basis.md"))
            item["units"] = [unit("f", 0x400, 10, **evidence)]
            (folder / "function_maps/synthetic.txt").write_text(
                f"# Image SHA-256 {sha}\n410 410-418\n420 420-430\n440 440-444\n")
            assembly, library = (folder / name / "synthetic.tsv" for name in ("assembly_maps", "library_maps"))
            assembly.write_text(f"# Image SHA-256 {sha}\n410-418\tcopy\tMMX\n")
            library.write_text(f"# Image SHA-256 {sha}\n420-430\t?sse_f@@YAXXZ\tidentical: sse.obj\n")
            result = summary(folder, item)
            self.assertEqual((result["total_bytes"], result["assembly_bytes"], result["library_bytes"]), (76, 8, 16))
            report = build_report(folder, item)
            self.assertEqual(report["measures"]["total_code"], "76")
            self.assertEqual(sum(int(u["measures"]["total_code"]) for u in report["units"]), 76)

            # A match without compiler evidence stays out; a counted one takes its bytes back.
            item["units"].append(unit("sse", 0x420, 16))
            result = summary(folder, item)
            self.assertEqual((result["total_bytes"], result["library_bytes"], result["candidate_bytes"]), (76, 16, 0))
            item["units"][1] = unit("sse", 0x420, 16, **evidence)
            result = summary(folder, item)
            self.assertEqual((result["total_bytes"], result["matched_bytes"]), (92, 26))
            self.assertNotIn("library_bytes", result)

            # No byte may leave the total twice, and a map belongs to its image.
            item["units"].pop()
            assembly.write_text(f"# Image SHA-256 {sha}\n42c-434\tcopy\tMMX\n")
            with self.assertRaisesRegex(ValueError, "on the assembly map and on the library map"):
                summary(folder, item)
            assembly.unlink()
            library.write_text(f"# Image SHA-256 {sha}\n7fc-800\tf\tidentical: sse.obj\n")
            with self.assertRaisesRegex(ValueError, "library function outside"):
                summary(folder, item)
            library.write_text("# Image SHA-256 ab\n420-430\tf\tidentical: sse.obj\n")
            with self.assertRaisesRegex(ValueError, "another image"):
                summary(folder, item)

    def test_the_versus_library_list_is_closed(self):
        """The owner approved these 48 functions. A longer list needs the owner's decision first."""
        path = Path(__file__).resolve().parent.parent / "pc/library_maps/steam-252084-versus.tsv"
        rows = assembly_map.load(path, "e3da0a152a8152af0c912e42dac8ef5378279b2ceb4f335f4efab070d45c80f3")
        self.assertLessEqual(len(rows), 48)
        self.assertLessEqual(sum(end - start for start, end, _, _ in rows), 10014)

    def test_the_versus_assembly_list_is_closed(self):
        """86 routines that two reviewers agreed on, and 26 that the owner added on 2026-12-23."""
        path = Path(__file__).resolve().parent.parent / "pc/assembly_maps/steam-252084-versus.tsv"
        rows = assembly_map.load(path, "e3da0a152a8152af0c912e42dac8ef5378279b2ceb4f335f4efab070d45c80f3")
        listed = [line for line in path.read_text(encoding="utf-8").splitlines() if line and line[0] != "#"]
        self.assertLessEqual(len(listed), 112)
        # Five intervals were corrected on 2026-12-23: filler left three routines, two took in their own.
        self.assertLessEqual(sum(end - start for start, end, _, _ in rows), 28995 + 14 + 4375 - 3 * 16 + 2 * 6)


if __name__ == "__main__":
    unittest.main()
