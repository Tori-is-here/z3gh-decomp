import hashlib
import struct
import sys
import tempfile
import unittest
import zipfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
import build
import guard
import progress
import setup
import verify

ELF = b"\x7fELF" + bytes(range(256)) * 20


def record(name: bytes, lba: int, size: int) -> bytes:
    r = bytearray(33 + len(name) + (33 + len(name)) % 2)
    r[0] = len(r)
    struct.pack_into("<I", r, 2, lba)
    struct.pack_into("<I", r, 10, size)
    r[32] = len(name)
    r[33:33 + len(name)] = name
    return bytes(r)


def iso() -> bytes:
    image = bytearray(30 * 2048)
    image[16 * 2048 + 1:16 * 2048 + 6] = b"CD001"
    image[16 * 2048 + 156:16 * 2048 + 190] = record(b"\0", 20, 2048)
    root = record(b"SLUS_209.98;1", 21, len(ELF))
    image[20 * 2048:20 * 2048 + len(root)] = root
    image[21 * 2048:21 * 2048 + len(ELF)] = ELF
    return bytes(image)


class Tools(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.dir = Path(tmp.name)

    def test_setup_reads_every_input_kind(self):
        (self.dir / "a.iso").write_bytes(iso())
        (self.dir / "a.elf").write_bytes(ELF)
        with zipfile.ZipFile(self.dir / "a.zip", "w") as z:
            z.writestr("SLUS_209.98", ELF)
        for name in ("a.iso", "a.elf", "a.zip"):
            self.assertEqual(setup.read_executable(self.dir / name), ELF, name)

    def test_setup_rejects_truncated_and_unknown(self):
        (self.dir / "a.iso").write_bytes(iso()[:21 * 2048 + 100])
        (self.dir / "b").write_bytes(b"hello")
        for name in ("a.iso", "b"):
            with self.assertRaises(ValueError):
                setup.read_executable(self.dir / name)
        self.assertIsNone(setup.identify(ELF, {"x": {"sha256": "0"}}))

    def test_verify(self):
        (self.dir / "f").write_bytes(ELF)
        good = hashlib.sha1(ELF).hexdigest()
        listing = f"# note\n{good}  f\n{'0' * 40}  f\n{good}  gone\n"
        self.assertEqual([s for _, s in verify.check(listing, self.dir)], ["OK", "DIFFERENT", "MISSING"])

    def test_guard(self):
        self.assertIsNone(guard.problem("src/a.c", b"int a;\n"))
        for name, data in (("orig/a", b"x"), ("a.c", ELF), ("a", b"\xff\xfe"), ("a", b"x" * 2_000_001)):
            self.assertIsNotNone(guard.problem(name, data))

    def test_known_address(self):
        self.assertEqual(build.known_address("D_00426A90"), 0x426A90)
        self.assertEqual(build.known_address("g_character_action_metadata_records"), 0x496120)
        self.assertIsNone(build.known_address("no_such_name"))

    def test_progress_never_rounds_up_to_done(self):
        rows = [{"code": "game", "size": "99999", "status": "matched"}, {"code": "game", "size": "1", "status": "no"}]
        self.assertIn("(99.99%)", progress.table(rows))


if __name__ == "__main__":
    unittest.main()
