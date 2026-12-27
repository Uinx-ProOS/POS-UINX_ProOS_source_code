#!/usr/bin/env bash
# Clean compile sweep separating host tools, freestanding ptlibc, legacy user apps, and kernel.
set -euo pipefail

mkdir -p build/all_obj
OK=0
FAIL=0
LOG="build/compile_report.txt"
: > "$LOG"

HOST_INCS=(
  -Itools/include -Itools/pcc/include -Itools/pbin/include
  -Itools/pmake/include -Itools/pautobuilder/include
  -Itools/prinit/include -Itools/ppy3/include -Ipbug/include
)
KERN_INCS=(
  -Ikernel/include -Iboot/prboot/include -Iproel/include
  -Iplibc/include -Iuser/include -Iuser/gui_compat/include
  -Iuser/install_tools/common
)

while IFS= read -r f; do
  obj="build/all_obj/$(echo "$f" | tr '/' '_').o"
  case "$f" in
    tools/ptlibc/*)
      flags=(-O2 -ffreestanding -nostdinc -Itools/ptlibc/include)
      ;;
    tools/*|pbug/*)
      flags=(-O2 "${HOST_INCS[@]}")
      ;;
    user/*/*.c|user/*/*/*.c)
      flags=(-O2 "${KERN_INCS[@]}")
      ;;
    user/*.c)
      flags=(-O2 "${KERN_INCS[@]}" -include user/include/proos_user_legacy.h)
      ;;
    *)
      flags=(-O2 "${KERN_INCS[@]}")
      ;;
  esac

  if cc "${flags[@]}" -c "$f" -o "$obj" 2>>"$LOG"; then
    OK=$((OK + 1))
  else
    echo "FAIL: $f" >> "$LOG"
    FAIL=$((FAIL + 1))
  fi
done < <(find boot kernel pbug plibc proel tools user -name '*.c' | sort)

echo "COMPILED OK=$OK  FAIL=$FAIL  (TOTAL=$((OK + FAIL)))"
if [ "$FAIL" -gt 0 ]; then
  echo "--- Remaining failures ---"
  grep '^FAIL:' "$LOG" || true
  echo "--- Top repeated errors ---"
  grep "error:" "$LOG" | sed -E 's|^[^:]+:[0-9]+:[0-9]+: ||' | sort | uniq -c | sort -nr | head -n 15
fi
