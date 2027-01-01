# Xtensa LX106 cross-compilation

## Navigation

- [Home](../../../README.md)
- [Parent: Common tools](../README.md)

This toolchain builds code for the ESP8266 on a Linux x86-64 host. It uses
Espressif's Xtensa LX106 GCC **8.4.0** bundle (`esp-2020r3`).

## Install

Setup uses Bash, coreutils, `tar`, and `gzip`, plus `curl` if downloading the
bundle. Set the absolute repository path and run setup from any directory:

```sh
export REPO_ROOT=/absolute/path/to/LearnOnTheEdge
bash "$REPO_ROOT/common/tools/xtensa/setup.sh"
```

If you already downloaded the archive, pass its path:

```sh
bash "$REPO_ROOT/common/tools/xtensa/setup.sh" \
    "$REPO_ROOT/common/hardware/esp8266/xtensa-lx106-elf-gcc8_4_0-esp-2020r3-linux-amd64.tar.gz"
```

Setup verifies the pinned SHA-256, then installs the toolchain alongside this
README. Repeated runs reuse the verified installation. The extracted bundle is
ignored by Git, and setup does not change `PATH`.

- [Official Espressif download](https://dl.espressif.com/dl/xtensa-lx106-elf-gcc8_4_0-esp-2020r3-linux-amd64.tar.gz)
- SHA-256: `0a1804b5e2231c6db8b72af6bc2a0f9a5b6994cfba29956d412651109f13fe7e`
- Compiler prefix: `xtensa-lx106-elf-`

## Build

For a CMake project targeting the ESP8266, configure a separate build directory:

```sh
cmake -S . -B build/esp8266 \
    -DCMAKE_TOOLCHAIN_FILE="$REPO_ROOT/common/tools/xtensa/toolchain.cmake"
cmake --build build/esp8266
```

The toolchain file uses C, C++, and assembly tools from the installed bundle
and lets CMake check the compiler without linking an executable. A firmware
project must supply its startup code, linker script, and any SDK dependencies.
Use the [shared Python environment](../pythonenv/README.md) for `esptool` when
you have a firmware image ready to flash.
