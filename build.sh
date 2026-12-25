#!/usr/bin/env bash
# Usage: ./build.sh [linux|windows|all] [debug|release|all]
#        ./build.sh installer
#   ./build.sh                  -> everything (Linux + Windows, Debug + Release)
#   ./build.sh windows release  -> Windows Release only (MinGW cross-compile)
#   ./build.sh installer        -> Windows Release + setup .exe (needs NSIS)
set -euo pipefail
cd "$(dirname "$0")"

if [[ "${1:-}" == installer ]]; then
    echo "=== windows-release + installer ==="
    cmake --preset windows-release
    cmake --build --preset windows-release --target installer
    exit 0
fi

platforms="${1:-all}"
configs="${2:-all}"
[[ "$platforms" == all ]] && platforms="linux windows"
[[ "$configs"   == all ]] && configs="debug release"

for p in $platforms; do
    for c in $configs; do
        case "$p-$c" in
            linux-debug|linux-release|windows-debug|windows-release) ;;
            *) echo "Usage: $0 [linux|windows|all] [debug|release|all]  |  $0 installer"; exit 1 ;;
        esac
        echo "=== $p-$c ==="
        cmake --preset "$p-$c"
        cmake --build --preset "$p-$c"
    done
done
