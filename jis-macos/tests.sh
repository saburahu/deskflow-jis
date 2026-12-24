#!/bin/bash
# SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
set -eu
cd build/src/unittests/platform
for type in 40 42; do
  echo "extern \"C\" unsigned char LMGetKbdType(){return $type;}" > keyboard.cpp
  clang++ -arch arm64 -c keyboard.cpp -o keyboard.o
  sed "s/-o OSXKeyStateTests /keyboard.o -o Keys$type /" CMakeFiles/OSXKeyStateTests.dir/link.txt > test-link.sh
  sh test-link.sh
  ./Keys$type jisYen jisEvents mapModifiersFromOSX_OSXMask -v2 > "$type.log" 2>&1
  grep Totals "$type.log"
  test "$(grep -c ids.front "$type.log")" = 12
done
