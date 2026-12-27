#!/bin/sh
# Builds tests/modules.cpp and two test DLLs as 32-bit Windows programs and runs them under wine.
set -e
cd "$(dirname "$0")"
out=../build/modules_test
mkdir -p "$out"
printf 'extern "C" __declspec(dllexport) int Plain() { return 1; }\n' >"$out/plain.cpp"
printf 'unsigned old; extern "C" __declspec(dllexport) void Detour(unsigned f) { old = f; }\n' >"$out/detour.cpp"
i686-w64-mingw32-g++ -O2 -shared -static "$out/plain.cpp" -o "$out/plain.dll"
i686-w64-mingw32-g++ -O2 -shared -static "$out/detour.cpp" -o "$out/detour.dll"
i686-w64-mingw32-g++ -O2 -std=c++20 -static -I../src -include windows.h modules.cpp ../src/support/modules.cpp \
  -o ../build/modules_test.exe
cd ../build && WINEDEBUG=-all wine modules_test.exe
