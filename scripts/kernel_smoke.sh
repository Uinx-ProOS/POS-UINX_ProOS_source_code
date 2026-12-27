#!/usr/bin/env bash
# Compiles modern ProOS 64-bit kernel subsystem packs into build/kernel_smoke/.
set -euo pipefail

OUT="build/kernel_smoke"
mkdir -p "$OUT"
OK=0
FAIL=0

for dir in kernel/memprot kernel/virt kernel/posix kernel/linux_compat kernel/bsd_compat kernel/libk; do
  [ -d "$dir" ] || continue
  for f in "$dir"/*.c; do
    [ -f "$f" ] || continue
    obj="$OUT/$(echo "$f" | tr '/' '_').o"
    if cc -O2 -Wall -Wextra -Ikernel/include -c "$f" -o "$obj"; then
      OK=$((OK + 1))
    else
      echo "[FAIL] $f"
      FAIL=$((FAIL + 1))
    fi
  done
done

echo "KERNEL_SUBSYSTEMS OK=$OK FAIL=$FAIL"
[ "$FAIL" -eq 0 ]
