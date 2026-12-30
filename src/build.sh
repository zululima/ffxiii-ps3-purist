#!/bin/sh
# SPDX-License-Identifier: AGPL-3.0-or-later
# Builds the add-on into src/build with clang, lld and llvm-dlltool, no Windows SDK.
set -eu
here=$(cd "$(dirname "$0")" && pwd)
src=$here/plugins/instant-exit out=$here/build
mkdir -p "$out"
for library in kernel32 user32; do
  llvm-dlltool -m i386 -k -d "$src/$library.def" -l "$out/$library.lib"
done
clang --target=i686-pc-windows-msvc -std=c17 -Wall -Wextra -Werror -O2 -ffreestanding -fno-builtin \
  -fno-stack-protector -mno-sse -c "$src/instant-exit.c" -o "$out/instant-exit.obj"
lld-link /dll /machine:x86 /nodefaultlib /entry:DllMain /safeseh:no /subsystem:windows /timestamp:0 \
  /noimplib "/out:$out/ffxiii-instant-exit.dll" \
  "$out/instant-exit.obj" "$out/kernel32.lib" "$out/user32.lib"
echo "built: $out/ffxiii-instant-exit.dll"
