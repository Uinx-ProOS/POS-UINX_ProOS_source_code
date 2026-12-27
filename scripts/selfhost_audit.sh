#!/usr/bin/env bash
# Audits ProOS.pmk to ensure ZERO host cc/gcc/clang/as/ld/ar/pvem references.
set -euo pipefail

PMK="${1:-ProOS.pmk}"
if [ ! -f "$PMK" ]; then
  echo "[ERR] Missing $PMK" >&2
  exit 1
fi

FAIL=0
# Strip comment lines before checking commands
BODY="$(grep -v '^[[:space:]]*#' "$PMK")"

if printf '%s\n' "$BODY" | grep -Eq '\b(HOST_CC|HOST_AR|gcc|clang|llvm-as|lld|pvem)\b|(^|[[:space:]])(cc|as|ld|ar)([[:space:]]|$)'; then
  echo "[FAIL] Found forbidden host compiler/linker/pvem reference in $PMK:" >&2
  printf '%s\n' "$BODY" | grep -En '\b(HOST_CC|HOST_AR|gcc|clang|llvm-as|lld|pvem)\b|(^|[[:space:]])(cc|as|ld|ar)([[:space:]]|$)' >&2
  FAIL=1
fi

# Verify every recipe line after a target uses a real leading TAB
if awk '/^[A-Za-z0-9_.-]+:/{in_rule=1; next} /^$/{in_rule=0; next} in_rule && /^ +/{print "Line " NR ": space-indented recipe: " $0; bad=1} END{exit bad}' "$PMK"; then
  :
else
  echo "[FAIL] Non-TAB recipe indentation detected in $PMK" >&2
  FAIL=1
fi

if [ "$FAIL" -ne 0 ]; then
  exit 1
fi
echo "SELFHOST_AUDIT_PASS ($PMK: zero host cc/gcc/clang/as/ld/ar/pvem, real TABs verified)"
