# ProOS (v0.9-rc1)

An open-source, UINX-like 64-bit operating system project (`Proel` kernel + native toolchain + `pvem` emulator), licensed under **GNU GPL v3.0 (`GPL-3.0-or-later`)**

> **Status (`v0.9-rc1`):** Host toolchain (`pmake`, `pcc`, `pas`, `pld`, `pnm`, `pobjdump`, `pautobuilder`, `pvem`, `ptlibc`) builds and passes standalone checks. Many newly added 64-bit kernel/driver/network/userspace modules compile cleanly standalone (`-Wall -Wextra -Werror`) and are being wired into the kernel boot path toward `v1.0.0`

## Highlights

- **TTY-first core** (`Proel` kernel) with optional userspace compatibility layer (`user/gui_compat/`)
- **Native toolchain**: `pcc`, `pas`, `pld`, `pnm`, `pobjdump`, `pmake`, `pautobuilder`, `ptlibc`, `prinit`, `ppy3`
- **Pro Virtual Emulator (`tools/pvem`)**: lightweight x86-64 subset emulator with COM1 UART and built-in `--selftest`
- **Subsystems**: `kernel/{core,arch,sys,adv,drivers,fs,fs2,net,net2,net3,unix,xv6}`, `tools/tc`, `user/{psh,psh_v2,coreutils,libpro,runtime,sysd,utils2}`

# How to build

``` bash
make -f ProOS.pmk host_tool
./build/host_tool/pmake install
pmake build

# ProOS-source-code
