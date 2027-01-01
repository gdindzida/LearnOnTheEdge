# ESP8266 RTOS SDK v3.4

- [Common tools](../README.md)
- [Espressif's v3.4 getting-started guide](https://docs.espressif.com/projects/esp8266-rtos-sdk/en/v3.4/get-started/index.html)
- [ESP8266 communication module starter project](../../../lanes/embedded/esp8266_communication_module/README.md)

This setup uses the existing [Xtensa LX106 toolchain](../xtensa/README.md) on
Linux x86-64. The SDK's build uses its bundled esptool and its own Python
virtual environment.

On Ubuntu, the host dependencies include:

```sh
sudo apt install build-essential cmake ninja-build git curl unzip util-linux python3-venv flex bison gperf libncurses-dev
```

From the repository root, install the compiler and SDK:

```sh
bash common/tools/xtensa/setup.sh
bash common/tools/esp8266-rtos-sdk/setup.sh
```

SDK setup downloads and verifies [Espressif's v3.4 release ZIP](https://github.com/espressif/ESP8266_RTOS_SDK/releases/download/v3.4/ESP8266_RTOS_SDK-v3.4.zip).
If you already have that ZIP, pass its path as the first argument to `setup.sh`.
Use Espressif's release ZIP, which includes the required components, rather
than GitHub's generated source archive. Git ignores the installed SDK and its
virtual environment.

In each Bash session where you want to build SDK projects, run:

```sh
source common/tools/esp8266-rtos-sdk/env.sh
```

This selects the SDK's Python environment, sets `IDF_PATH`, and adds the
Xtensa compiler to `PATH`. Keep paths to the SDK and its projects free of
spaces; the SDK build system requires this.
