#!/bin/sh
# Build the Windows smoke test separately. Run it beside Leonida.dll.
set -eu
cd "$(dirname "$0")"
test -f out/Leonida.dll || sh build.sh
zig cc -target x86_64-windows-gnu -O2 -Wall -Wextra -Werror tests/test_windows.c -o out/test-windows.exe
cd out
if [ -n "${WINE:-}" ]; then
    "$WINE" test-windows.exe
else
    echo "Sous Windows, lancer test-windows.exe depuis native/out."
fi
