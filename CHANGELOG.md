# ProOS Changelog

## v1.0-rc1 (2026-12-26)
- Added 80 new kernel & userspace modules (160 C/H files):
  - `kernel/mm2/` (`buddy64`, `vma64`, `pagecache64`, `pgfault64`, `zswap64`, `numa64`, `kmempool64`, `tlb64`)
  - `kernel/sched/` (`cfs64`, `rt64`, `rwlock64`, `condvar64`, `waitq64`, `workq64`, `hrtimer64`, `cpuidle64`)
  - `kernel/io/` (`blk_mq64`, `dma64`, `chardev64`, `pcie_ecam64`, `usb_xhci64`, `virtio_blk64`, `virtio_console64`, `evdev64`)
  - `kernel/sec/` (`aes128` FIPS 197, `cap64`, `seccomp64`, `acl64`, `hmac_sha256`, `pbkdf2_sha256`, `gcm_ghash`, `keyring64`)
  - `kernel/vfs2/`, `kernel/net4/`, `kernel/debug/`, `kernel/boot2/`
  - `user/services/` (8 modules) and `user/libs/` (8 modules incl. `ringbuf64`)
- Added real USB/disk install utilities in `user/install_tools/`:
  - `gpttool`, `mkfs.fat32`, `mkfs.ext2`, `proinstall`, `pro_sysutils`
- Moved welcome banner to init system (`tools/prinit/include/prinit_banner.h`, `user/etc/proos_motd`) with `psh $ ` shell prompt.
- Updated repository layout to **133 directories, 726 files** (prior to release cleanup).

## v0.9-rc1
- Initial public GPL-3.0 release (`Proel`, native toolchain, `pvem` v0.1.0, `psh` + coreutils).
