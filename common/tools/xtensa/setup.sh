#!/usr/bin/env bash
# Install a pinned Linux x86-64 -> ESP8266 GNU toolchain.
set -euo pipefail

fail() { printf 'Error: %s\n' "$*" >&2; exit 1; }
[[ $# -le 1 ]] || fail "Usage: bash $0 [local-archive.tar.gz]"
for tool in uname dirname mktemp sha256sum tar gzip mv rm; do
    command -v "$tool" >/dev/null || fail "Missing prerequisite: $tool"
done
[[ $(uname -s) == Linux && $(uname -m) == x86_64 ]] ||
    fail 'This bundle requires a Linux x86-64 host.'

script_dir=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
bundle=xtensa-lx106-elf-gcc8_4_0-esp-2020r3-linux-amd64
archive=$bundle.tar.gz
checksum=0a1804b5e2231c6db8b72af6bc2a0f9a5b6994cfba29956d412651109f13fe7e
url=https://dl.espressif.com/dl/$archive
install_dir=$script_dir/$bundle

validate() {
    local prefix=$1/bin/xtensa-lx106-elf
    [[ -x $prefix-gcc && -x $prefix-g++ ]] &&
    [[ $("$prefix-gcc" -dumpmachine) == xtensa-lx106-elf ]] &&
    [[ $("$prefix-gcc" -dumpfullversion) == 8.4.0 ]]
}

verified_install() {
    [[ -f $install_dir/.verified-sha256 ]] &&
    [[ $(< "$install_dir/.verified-sha256") == "$checksum" ]] &&
    validate "$install_dir"
}

if [[ -e $install_dir || -L $install_dir ]]; then
    verified_install || fail "Incomplete installation: remove $install_dir and rerun setup."
    printf 'Toolchain already installed: %s\n' "$install_dir"
    exit 0
fi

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
tar -xzf "$work_dir/$archive" -C "$work_dir"
validate "$work_dir/xtensa-lx106-elf" || fail 'Extracted compiler validation failed.'
printf '%s\n' "$checksum" > "$work_dir/xtensa-lx106-elf/.verified-sha256"

if mv -T -- "$work_dir/xtensa-lx106-elf" "$install_dir"; then
    printf 'Installed toolchain: %s\n' "$install_dir"
else
    verified_install || fail "Cannot install the toolchain at $install_dir."
    printf 'Toolchain already installed: %s\n' "$install_dir"
fi
