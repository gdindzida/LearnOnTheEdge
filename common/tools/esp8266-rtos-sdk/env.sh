# Source this file in Bash to use the ESP8266 RTOS SDK in the current shell.
if [[ ${BASH_SOURCE[0]} == "$0" ]]; then
    printf 'Source this file instead: source %s\n' "$0" >&2
    exit 1
fi

_esp8266_tools=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
_esp8266_sdk=$_esp8266_tools/ESP8266_RTOS_SDK-v3.4
_esp8266_bin=$_esp8266_tools/../xtensa/xtensa-lx106-elf-gcc8_4_0-esp-2020r3-linux-amd64/bin
if [[ ! -f $_esp8266_sdk/make/project.mk || ! -f $_esp8266_tools/.venv/bin/activate ]]; then
    printf 'Run bash "%s/setup.sh" first.\n' "$_esp8266_tools" >&2
    unset _esp8266_tools _esp8266_sdk _esp8266_bin
    return 1
fi
if [[ ! -x $_esp8266_bin/xtensa-lx106-elf-gcc ]]; then
    printf 'Run bash "%s/../xtensa/setup.sh" first.\n' "$_esp8266_tools" >&2
    unset _esp8266_tools _esp8266_sdk _esp8266_bin
    return 1
fi

source "$_esp8266_tools/.venv/bin/activate"
export IDF_PATH="$_esp8266_sdk"
export PATH="$_esp8266_bin:$PATH"
unset _esp8266_tools _esp8266_sdk _esp8266_bin
