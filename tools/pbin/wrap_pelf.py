#!/usr/bin/env python3
import os, struct, sys

PELF_MAGIC = 0x464C4550
PELF_TYPE_EXEC = 2

if len(sys.argv) != 3:
    sys.exit("Usage: wrap_pelf.py <input> <output>")

src, dst = sys.argv[1], sys.argv[2]
data = open(src, "rb").read()
hdr = struct.pack("<IIIIIIII", PELF_MAGIC, 1, PELF_TYPE_EXEC, 32, 0x08048000, 32, len(data), 0)
with open(dst, "wb") as f:
    f.write(hdr + data)
os.chmod(dst, 0o755)
print(f"wrap_pelf: {src} -> {dst} (PELF/EXEC, {len(data)} bytes)")
