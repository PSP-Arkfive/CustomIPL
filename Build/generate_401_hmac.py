#!/usr/bin/env python3

import argparse
import os
from pathlib import Path
import re
import struct
import subprocess
import tempfile


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--source", type=Path, required=True)
    parser.add_argument("--stage1", type=Path, required=True)
    parser.add_argument("--model", choices=("01G", "02G"), required=True)
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()

    if not args.source.is_file():
        parser.error(f"pspdecrypt source does not exist: {args.source}")
    stage1 = args.stage1.read_bytes()
    expected_size = {"01G": 0x20fd0, "02G": 0x210d0}[args.model]
    if len(stage1) != expected_size:
        raise ValueError(
            f"Unexpected {args.model} 4.01 stage-one size in {args.stage1}: "
            f"got {len(stage1)} bytes, expected {expected_size}; check IPL_INPUT"
        )
    for offset, expected in ((0x5c, 0x3c06040f), (0x60, 0x24c61f80),
                             (0xeb8, 0x0d03c332)):
        if struct.unpack_from("<I", stage1, offset)[0] != expected:
            raise ValueError(f"Unexpected {args.model} 4.01 stage-one instructions")
    record_id = struct.unpack_from("<I", stage1, 0x1f80)[0]

    source = args.source.read_text()
    start = source.index("g_keys {")
    end = source.index("\n};", start)
    records = []
    for line in source[start:end].splitlines():
        line = line.split("//", 1)[0]
        values = [int(value, 16) for value in re.findall(r"0x[0-9a-fA-F]+", line)]
        if len(values) == 9 and values[0] == record_id:
            records.append(struct.pack("<8I", *values[1:]))
    if len(records) != 1:
        raise ValueError(f"Expected one {args.model} 4.01 integrity record, got {len(records)}")

    output = args.output.resolve()
    os.umask(0o077)
    with tempfile.TemporaryDirectory(prefix="cipl-401-") as tmp:
        directory = Path(tmp)
        (directory / "record.bin").write_bytes(records[0])
        subprocess.run(
            ["psp-objcopy", "-I", "binary", "-O", "elf32-littlemips", "-B", "mips",
             "--rename-section", ".data=.rodata,alloc,load,readonly,data,contents",
             "record.bin", str(output)],
            cwd=directory, check=True,
        )


if __name__ == "__main__":
    main()
