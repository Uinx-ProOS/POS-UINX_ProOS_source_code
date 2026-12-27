#!/usr/bin/env bash
# End-to-end test: real cross-file PELF v2 relocation via pcc -> pas -> pld -> pnm -> pobjdump
set -euo pipefail

OUT="build/proos/reloc_test"
mkdir -p "$OUT"

cat << 'EOF_CALLEE' > "$OUT/math_mod.c"
int add_one(int x) { return x + 1; }
EOF_CALLEE

cat << 'EOF_CALLER' > "$OUT/proel_entry.c"
int _start(void) { return add_one(41); }
EOF_CALLER

./build/toolchain/pcc --target=uinx-pro-x64-pelf -m64 -c "$OUT/math_mod.c" -o "$OUT/math_mod.o"
./build/toolchain/pcc --target=uinx-pro-x64-pelf -m64 -c "$OUT/proel_entry.c" -o "$OUT/proel_entry.o"
./build/toolchain/pld -f pelf -t kern -T 0x100000 -o "$OUT/proel_kern.pelf" "$OUT/proel_entry.o" "$OUT/math_mod.o"
./build/toolchain/pnm "$OUT/proel_kern.pelf"
./build/toolchain/pobjdump "$OUT/proel_kern.pelf"
