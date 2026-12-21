#!/bin/sh
set -eu
cd "$(dirname "$0")"
sh build.sh
gcc -Wall -Wextra -Werror -std=c11 -fsanitize=undefined -fno-sanitize-recover=all -Iout tests/test_host.c -lm -o out/test-host
./out/test-host
python3 tests/test_visit.py
python3 tests/test_pe.py
