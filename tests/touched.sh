#!/bin/sh
# Builds tests/touched.cpp as a 32-bit Windows program and runs it under wine.
set -e
cd "$(dirname "$0")"
mkdir -p ../build
i686-w64-mingw32-g++ -O2 -std=c++20 -static -I../src touched.cpp -o ../build/touched_test.exe
WINEDEBUG=-all wine ../build/touched_test.exe
