import hashlib
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch
from zipfile import ZipFile

import prepare


class PreparationTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        self.root = Path(temp.name)
        self.data = self.root / "data"
        self.data.mkdir()
        expected = {"Levels.dat": (4, hashlib.sha256(b"data").hexdigest())}
        mock = patch.object(prepare, "ANDROID", expected)
        mock.start()
        self.addCleanup(mock.stop)

    def test_allowlist(self):
        src = self.root / "game.zip"
        with ZipFile(src, "w") as z:
            z.writestr("lswtcs/Levels.dat", b"data")
            z.writestr("lswtcs/SavedGames/SaveGame0", b"private")
            z.writestr("../outside", b"ignored")
        prepare.stage_data(src, self.data)
        self.assertEqual(list(self.data.iterdir()), [self.data / "Levels.dat"])
        self.assertFalse((self.root / "outside").exists())

    def test_duplicate_leaf(self):
        src = self.root / "game.zip"
        with ZipFile(src, "w") as z:
            z.writestr("lswtcs/Levels.dat", b"data")
            z.writestr("Levels.dat", b"data")
        with self.assertRaises(ValueError):
            prepare.stage_data(src, self.data)

    def test_wrong_build(self):
        (self.root / "Levels.dat").write_bytes(b"xxxx")
        with self.assertRaises(ValueError):
            prepare.stage_data(self.root, self.data)

    def test_no_overwrite(self):
        with self.assertRaises(FileExistsError):
            prepare.prepare(self.root, self.root, self.root, self.data)

    def test_release_input(self):
        loader = Path("dist/VitaLab-00.82-loader.vpk")
        if not loader.exists():
            self.skipTest("Build Release or use the release kit")
        with ZipFile(loader) as z:
            self.assertEqual(sorted(z.namelist()), sorted(prepare.CORE))
            for name in prepare.CORE:
                self.assertEqual(
                    hashlib.sha256(z.read(name)).hexdigest(), prepare.FILES[name]
                )


if __name__ == "__main__":
    unittest.main()
