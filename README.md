# ProOS (v1.0-rc1)

An open-source, UNIX-like 64-bit operating system project (`Proel` kernel + native toolchain + `pvem` emulator), licensed under **GNU GPL v3.0** (`GPL-3.0-or-later`).

> **Status (`v1.0-rc1`):** Host toolchain (`pmake`, `pcc`, `pas`, `pld`, `pnm`, `pobjdump`, `pautobuilder`, `pvem`, `ptlibc`, `prinit`, `ppy3`) and `user/install_tools/` compile cleanly with `-O2 -Wall -Wextra -Werror`. Standalone 64-bit kernel/driver/network/userspace modules are present and are being integrated into the single bootable `proel.pelf` QEMU boot path toward `v1.0.0`.

## Highlights
- **TTY-first core (`Proel` kernel)** with optional userspace compatibility layer (`user/gui_compat/`).
- **Init-owned welcome banner (`prinit`)** handing off to `psh $ `:
  ```text
  Welcome to pro OS, it is UINX-like, you can run pcc, and more toolkit
  Get to https://github.com/Uinx-ProOS/ProOS-source-code for more information
  psh $
  ```
- **Native toolchain:** `pcc`, `pas`, `pld`, `pnm`, `pobjdump`, `pmake`, `pautobuilder`, `ptlibc`, `prinit`, `ppy3`.
- **Pro Virtual Emulator (`tools/pvem`):** lightweight x86-64 subset emulator with COM1 UART and `--selftest`.
- **Install tools (`user/install_tools`):** `gpttool` (GPT + CRC32), `mkfs.fat32`, `mkfs.ext2`, `proinstall`, `pro_sysutils`.
- **Kernel subsystems:** `arch`, `core`, `adv`, `boot2`, `crypto`, `debug`, `drivers`, `fs`, `fs2`, `gui`, `io`, `ipc`, `lib`, `loader`, `mm`, `mm2`, `net`, `net2`, `net3`, `net4`, `proc`, `sched`, `sec`, `sys`, `unix`, `vfs2`, `xv6`.
- **Userspace:** `psh`, `psh_v2`, `coreutils`, `gui_compat`, `install_tools`, `libpro`, `libs`, `runtime`, `services`, `sysd`, `utils2`.

## How to build
```bash
make -f ProOS.pmk host_tool
./build/host_tool/pmake install
pmake build
```

## Build install tools
```bash
make -C user/install_tools -f ProOS.pmk build
```

## License
GNU General Public License v3.0 (`GPL-3.0-or-later`). See [LICENSE](LICENSE).
