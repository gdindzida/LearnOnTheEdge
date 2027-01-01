# ESP8266 communication module

This starter uses Espressif's [ESP8266 RTOS SDK v3.4 `hello_world` example](https://github.com/espressif/ESP8266_RTOS_SDK/tree/v3.4/examples/get-started/hello_world).
It prints chip information once at startup, then prints `Hello world!` every
10 seconds. The firmware entry point is `app_main()` in
[`main/hello_world_main.c`](main/hello_world_main.c).

## Build

Follow the [SDK setup](../../../common/tools/esp8266-rtos-sdk/README.md), then
run from the repository root:

```sh
source common/tools/esp8266-rtos-sdk/env.sh
cd lanes/embedded/esp8266_communication_module
cmake -S . -B build/esp8266 -G Ninja
cmake --build build/esp8266
```

The SDK's CMake integration selects the Xtensa compiler and generates the
bootloader, partition table, and application images in `build/esp8266/`. To
change the board or SDK settings, run `cmake --build build/esp8266 --target menuconfig`.

## Flash and monitor

From the project directory, with the SDK environment still active:

```sh
python "$IDF_PATH/tools/idf.py" -B build/esp8266 -p /dev/ttyUSB0 flash monitor
```

Change `-p` if the board appears on a different port. Exit the monitor with
Ctrl+].
