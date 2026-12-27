# ProOS Changelog

## v1.0-rc3 (2026-12-26)
- Added `kernel/virt/` (6 modules): `cpuid64`, `msr64`, `mp_boot64`, `tsc64`, `fpu_sse64`, `apic_timer64`.
- Added `kernel/posix/` (8 modules): `errno_map64`, `time_spec64`, `stat_mode64`, `poll_select64`, `rlimit64`, `uname64`, `dirent64`, `term_line64`.
- Added `user/tools/` (4 modules): `phash64`, `psort64`, `pdiff64`, `pcalc64`.
- Follows `kernel/memprot/` (8) + `tools/tc2/` (8) and removal of `tools/pvem/`.

## v1.0-rc1
- Added 80 kernel/userspace modules, `user/install_tools/`, and init-owned welcome banner with `psh $ `.

## 1.1-rc1 (POS/UINX)
- Renamed project branding to `professional operating system UINX distribution POS/UINX`.
- Updated repository URL to `https://github.com/Uinx-ProOS/POS-UINX_ProOS_source_code`.
- Self-hosting cutover in `ProOS.pmk` (zero host `cc`/`gcc`/`clang`/`as`/`ld`/`ar`/`pvem`, real TABs verified).
- Added native POSIX archiver `par` (`tools/pbin/src/par.c`), `selfhost_driver`, and `sysv_emit64`.
- Enabled x86-64 `bits 64`, `rax..r15`, REX prefix encoding, and 64-bit `push`/`pop` in `pas`.
- Added C cast support, `void *` parameter fix, and freestanding `stddef.h`/`stdarg.h` in `pcc`/`ptlibc`.
- Added `x86`/`ARM64` portability guards for `io64.h` and kernel inline asm.
