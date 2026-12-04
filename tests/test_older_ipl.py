import os
from pathlib import Path
import struct
import subprocess
import unittest


ROOT = Path(__file__).resolve().parents[1]
HEADER = ROOT / "NewIPL/ipl_stage1_payload/fw620_639.h"
MODELS = {"620": ("01", "02", "03", "04", "05"),
          "639": ("01", "02", "03", "04", "05", "07", "09")}


def definitions(firmware, model):
    result = subprocess.run(
        ["cpp", "-dM", "-E", f"-DPSP_FW={firmware}", f"-DIPL_{model}G=1",
         "-include", str(HEADER), "-"],
        input="", text=True, capture_output=True, check=True,
    )
    return {parts[1]: int(parts[2], 0) for line in result.stdout.splitlines()
            if len(parts := line.split()) == 3 and parts[1] in {
                "ERASE_RAM_START", "RESET_VECTOR_ADDRESS", "PRE_STAGE2_ADDR",
                "ROM_HMAC_ADDRESS", "STAGE2_PATCH_INJECTION_ADDRESS",
                "CLEAR_STRACHPAD_ADDRESS", "ENTRY_POINT_ADDRESS", "SET_SEED_ADDRESS",
            }}


def word(data, offset):
    return struct.unpack_from("<I", data, offset)[0]


def package(path):
    data = path.read_bytes()
    count = word(data, 0)
    position = 4
    files = {}
    for _ in range(count):
        size = word(data, position)
        name_size = data[position + 4]
        position += 5
        name = data[position:position + name_size].decode("ascii")
        position += name_size
        if name in files or position + size > len(data):
            raise ValueError(f"Invalid package entry: {name}")
        files[name] = data[position:position + size]
        position += size
    if position != len(data):
        raise ValueError("Invalid package length")
    return files


class OlderIPLTests(unittest.TestCase):
    def test_unsupported_models_are_rejected(self):
        for firmware, model in (("620", "07"), ("620", "09"), ("639", "11")):
            with self.subTest(firmware=firmware, model=model):
                result = subprocess.run(
                    ["cpp", "-E", f"-DPSP_FW={firmware}", f"-DIPL_{model}G=1",
                     "-include", str(HEADER), "-"],
                    input="", text=True, capture_output=True,
                )
                self.assertNotEqual(result.returncode, 0)

    def test_original_ipl_hooks(self):
        if not all(os.getenv(f"IPL_STAGES_{fw}") for fw in MODELS):
            self.skipTest("Set IPL_STAGES_620 and IPL_STAGES_639 to extracted IPL stages")
        for firmware, models in MODELS.items():
            directory = Path(os.environ[f"IPL_STAGES_{firmware}"])
            for model in models:
                with self.subTest(firmware=firmware, model=model):
                    stage1, stage2, reboot = (
                        (directory / f"stage{stage}_nandipl_{model}g").read_bytes()
                        for stage in (1, 2, 3)
                    )
                    d = definitions(firmware, model)
                    for name, expected in (
                        ("ERASE_RAM_START", 0x0D03B371),
                        ("RESET_VECTOR_ADDRESS", 0x3C08BFD0),
                        ("PRE_STAGE2_ADDR", 0x3C190400),
                        ("ROM_HMAC_ADDRESS", 0x0D03B381),
                    ):
                        self.assertEqual(word(stage1, d[name] - 0x40EC000), expected)
                    injection = d["STAGE2_PATCH_INJECTION_ADDRESS"] - 0x4000000
                    self.assertEqual(word(stage2, injection), 0x0D000137)
                    clear = d["CLEAR_STRACHPAD_ADDRESS"] - 0x4000000
                    self.assertEqual(word(stage2, clear - 8), 0x3C040001)
                    self.assertEqual(word(stage2, clear - 4), 0x00002821)
                    self.assertEqual(word(stage2, clear) >> 26, 3)
                    self.assertEqual(word(stage2, clear + 4), 0x24064000)
                    entry = d["ENTRY_POINT_ADDRESS"] - 0x4000000
                    self.assertEqual(struct.unpack_from("<4I", stage2, entry),
                                     (0x3C198860, 0x3C1D887F, 0x37BDFFC0, 0x03200008))
                    if model != "01":
                        seed = d["SET_SEED_ADDRESS"] - 0x4000000
                        self.assertEqual(struct.unpack_from("<3I", stage2, seed - 12),
                                         (0x27A50030, 0x27A60040, 0x27A70050))
                        self.assertEqual(word(stage2, seed) >> 26, 3)
                        self.assertEqual(word(stage2, seed + 4), 0x02202021)

                    words = struct.unpack(f"<{len(reboot) // 4}I",
                                          reboot[:len(reboot) // 4 * 4])
                    self.assertEqual(sum(
                        words[i] == 0x8FA40004 and
                        (words[i + 1] == 0x8FA50008 or words[i + 2] == 0x8FA50008)
                        for i in range(len(words) - 2)), 1)
                    for signature in (0x25AC003F, 0x01F7702B):
                        self.assertIn(signature, words)

    def test_packages(self):
        if not os.getenv("CIPL_DIST") or not all(
                os.getenv(f"IPL_RESOURCES_{fw}") and os.getenv(f"IPL_STAGES_{fw}")
                for fw in MODELS):
            self.skipTest("Set CIPL_DIST, IPL_RESOURCES_620/639 and IPL_STAGES_620/639")
        for firmware, models in MODELS.items():
            stages = Path(os.environ[f"IPL_STAGES_{firmware}"])
            resources = Path(os.environ[f"IPL_RESOURCES_{firmware}"])
            for cfw in ("PRO", "LME"):
                with self.subTest(firmware=firmware, cfw=cfw):
                    files = package(Path(os.environ["CIPL_DIST"]) / f"CIPL{firmware}.{cfw}")
                    expected = {"msipl.bin", "msipl.raw"} | {
                        f"msipl_{model}g.bin" for model in models}
                    self.assertEqual(set(files), expected)
                    self.assertIn(f"/TM/{firmware}{cfw}/msipl_01g.bin".encode(),
                                  files["msipl.raw"])
                    for model in models:
                        image = files[f"msipl_{model}g.bin"]
                        hmac = (resources / f"rom_hmac_{model}G.bin").read_bytes()
                        self.assertIn(hmac, image[:0xC000])
                        if model != "01":
                            seed_xor = (stages / f"scxor_nandipl_{model}g").read_bytes()
                            self.assertIn(seed_xor, image[:0xC000])
                        self.assertEqual(image[0xC000:],
                                         (stages / f"stage1_nandipl_{model}g").read_bytes())

    def test_660_packages_keep_ark_msipl(self):
        if not os.getenv("CIPL_DIST"):
            self.skipTest("Set CIPL_DIST to check existing 6.60 packages")
        directory = Path(os.environ["CIPL_DIST"])
        ark = package(directory / "CIPL.ARK")
        names = {"msipl.bin", "msipl.raw"} | {
            f"msipl_{model}g.bin" for model in ("01", "02", "03", "04", "05", "07", "09", "11")}
        for cfw in ("PRO", "LME"):
            with self.subTest(cfw=cfw):
                files = package(directory / f"CIPL660.{cfw}")
                for name in names:
                    self.assertEqual(files[name], ark[name])


if __name__ == "__main__":
    unittest.main()
