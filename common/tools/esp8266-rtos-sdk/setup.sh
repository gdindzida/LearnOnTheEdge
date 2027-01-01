#!/usr/bin/env bash
# Install the official ESP8266 RTOS SDK release and its Python dependencies.
set -euo pipefail

fail() { printf 'Error: %s\n' "$*" >&2; exit 1; }
[[ $# -le 1 ]] || fail "Usage: bash $0 [local-release.zip]"
for tool in dirname mktemp sha256sum unzip flock python3 mv rm; do
    command -v "$tool" >/dev/null || fail "Missing prerequisite: $tool"
done

script_dir=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
bundle=ESP8266_RTOS_SDK-v3.4
archive=$bundle.zip
checksum=1e6c0da481f844de8eeb85dfb2db9d7c130cffc2047549eb34b3deaf9bd515c1
url=https://github.com/espressif/ESP8266_RTOS_SDK/releases/download/v3.4/$archive
sdk_dir=$script_dir/$bundle
venv_dir=$script_dir/.venv

# SDK extraction and virtual environment creation share a local install directory.
exec 9>"$script_dir/.setup.lock"
flock 9

if [[ -e $sdk_dir || -L $sdk_dir ]]; then
    [[ -f $sdk_dir/.verified-sha256 ]] &&
    [[ $(< "$sdk_dir/.verified-sha256") == "$checksum" ]] &&
    [[ -f $sdk_dir/make/project.mk && -f $sdk_dir/components/esptool_py/esptool/esptool.py ]] ||
        fail "Incomplete SDK installation: remove $sdk_dir and rerun setup."
else
    work_dir=$(mktemp -d "$script_dir/.setup.XXXXXXXX")
    trap 'rm -rf -- "$work_dir"' EXIT
    if [[ $# -eq 1 ]]; then
        [[ -f $1 && -r $1 ]] || fail "Cannot read archive: $1"
        cp -- "$1" "$work_dir/$archive"
    else
        command -v curl >/dev/null || fail 'Missing prerequisite: curl'
        curl --fail --location --retry 3 --output "$work_dir/$archive" "$url"
    fi
    (cd "$work_dir" && printf '%s  %s\n' "$checksum" "$archive" | sha256sum --check -) ||
        fail 'Archive checksum mismatch; installation aborted.'
    unzip -q "$work_dir/$archive" -d "$work_dir"
    extracted=$work_dir/ESP8266_RTOS_SDK
    [[ -f $extracted/make/project.mk && -f $extracted/components/esptool_py/esptool/esptool.py ]] ||
        fail 'The archive does not contain a complete ESP8266 RTOS SDK release.'
    printf '%s\n' "$checksum" > "$extracted/.verified-sha256"
    mv -T -- "$extracted" "$sdk_dir"
fi

python=$venv_dir/bin/python
requirements=$sdk_dir/requirements.txt
checker=$sdk_dir/tools/check_python_dependencies.py
if [[ ! -x $python || ! -f $venv_dir/bin/activate ]]; then
    python3 -m venv "$venv_dir"
fi
if ! IDF_PATH="$sdk_dir" "$python" "$checker" >/dev/null 2>&1; then
    # The SDK checker imports pkg_resources, which newer setuptools releases removed.
    "$python" -m pip install -r "$requirements" 'setuptools==80.9.0'
fi
IDF_PATH="$sdk_dir" "$python" "$checker"
printf 'ESP8266 RTOS SDK ready: %s\n' "$sdk_dir"
