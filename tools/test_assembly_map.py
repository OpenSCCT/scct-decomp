"""Assembly routines leave a target's total, matched or not, and never take counted code with them."""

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


if __name__ == "__main__":
    unittest.main()
