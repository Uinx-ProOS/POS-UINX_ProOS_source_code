#!/usr/bin/env bash
# One-time Stage 0 Seed Builder (GNU GPL v3.0 — GPL-3.0-or-later)
# Isolated from ProOS.pmk so the main build graph contains ZERO host cc/gcc/as/ld/ar.
# Only needed ONCE on a fresh machine where build/toolchain/pcc does not exist yet.
set -euo pipefail

SEED_CC="${SEED_CC:-cc}"
SEED_CFLAGS="${SEED_CFLAGS:--O2 -Wall -Wextra}"
OUT="build/toolchain"

mkdir -p "$OUT"
echo "[seed] Building initial ProOS toolchain binaries in $OUT using $SEED_CC ..."

"$SEED_CC" $SEED_CFLAGS -Itools/pmake/include \
  tools/pmake/src/vars.c tools/pmake/src/parser.c tools/pmake/src/exec.c tools/pmake/src/main.c \
  -o "$OUT/pmake"

"$SEED_CC" $SEED_CFLAGS -Itools/pcc/include \
  tools/pcc/src/util.c tools/pcc/src/ast.c tools/pcc/src/preproc.c tools/pcc/src/lexer.c \
  tools/pcc/src/parser.c tools/pcc/src/codegen.c tools/pcc/src/main.c \
  -o "$OUT/pcc"

"$SEED_CC" $SEED_CFLAGS -Itools/pbin/include \
  tools/pbin/pas/src/util.c tools/pbin/pas/src/symtab.c tools/pbin/pas/src/expr.c \
  tools/pbin/pas/src/encoder.c tools/pbin/pas/src/parser.c tools/pbin/pas/src/writers.c tools/pbin/pas/src/pelf_reloc_emit.c \
  tools/pbin/pas/src/main.c -o "$OUT/pas"

"$SEED_CC" $SEED_CFLAGS -Itools/pbin/include tools/pbin/src/pbin_common.c tools/pbin/src/pld.c -o "$OUT/pld"
"$SEED_CC" $SEED_CFLAGS -Itools/pbin/include tools/pbin/src/pbin_common.c tools/pbin/src/pnm.c -o "$OUT/pnm"
"$SEED_CC" $SEED_CFLAGS -Itools/pbin/include tools/pbin/src/pbin_common.c tools/pbin/src/pobjdump.c -o "$OUT/pobjdump"
"$SEED_CC" $SEED_CFLAGS tools/pbin/src/par.c -o "$OUT/par"

echo "[seed] Done. From now on run: ./build/toolchain/pmake -f ProOS.pmk all"
