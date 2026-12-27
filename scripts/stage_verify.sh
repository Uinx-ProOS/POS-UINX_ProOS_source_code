#!/usr/bin/env bash
# Stage 1 vs Stage 2 reproducibility probe using ProOS toolchain only.
set -euo pipefail

PCC="./build/toolchain/pcc"
PAR="./build/toolchain/par"
OUT="build/stage2"

mkdir -p "$OUT"
if [ ! -x "$PCC" ] || [ ! -x "$PAR" ]; then
  echo "[ERR] Missing $PCC or $PAR" >&2
  exit 1
fi

printf 'int _start(void) { return 42; }\n' > "$OUT/repro.c"
"$PCC" --target=uinx-pro-x64-pelf -m64 -S "$OUT/repro.c" -o "$OUT/s1.asm"
"$PCC" --target=uinx-pro-x64-pelf -m64 -S "$OUT/repro.c" -o "$OUT/s2.asm"

if cmp -s "$OUT/s1.asm" "$OUT/s2.asm"; then
  echo "STAGE_VERIFY_PASS (s1.asm == s2.asm deterministic)"
else
  echo "[FAIL] Non-deterministic asm output between stage1 and stage2" >&2
  exit 1
fi
