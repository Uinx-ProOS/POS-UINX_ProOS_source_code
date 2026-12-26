# ProOS Changelog

## v1.0-rc3 (2026-12-26)
- Added `kernel/virt/` (6 modules): `cpuid64`, `msr64`, `mp_boot64`, `tsc64`, `fpu_sse64`, `apic_timer64`.
- Added `kernel/posix/` (8 modules): `errno_map64`, `time_spec64`, `stat_mode64`, `poll_select64`, `rlimit64`, `uname64`, `dirent64`, `term_line64`.
- Added `user/tools/` (4 modules): `phash64`, `psort64`, `pdiff64`, `pcalc64`.
- Follows `kernel/memprot/` (8) + `tools/tc2/` (8) and removal of `tools/pvem/`.

## v1.0-rc1
- Added 80 kernel/userspace modules, `user/install_tools/`, and init-owned welcome banner with `psh $ `.
