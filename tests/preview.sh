#!/usr/bin/env bash
# SPDX-License-Identifier: MPL-2.0
# Run from the repository root on Linux. All replies are synthetic.
set -eu
mkdir -p build
cxx=${CXX:-c++}
sdk=${NBT_SDK_DIR:-../sdk}
opts=(-std=c++11 -fno-exceptions -fno-rtti -ffunction-sections -fdata-sections
      -Wl,--gc-sections -pthread -I"$sdk/include" -Isrc -O1 -Wall -Wextra)
bridge=("$sdk"/src/{log,clock,completion,diag,diag_channel,bridge_fd,parse}.cpp
        "$sdk/src/readers/diag_wire.cpp" "$sdk/ui/text.cpp")
"$cxx" "${opts[@]}" tests/fallback_test.cpp src/defs.cpp -o build/test-fallback
build/test-fallback
"$cxx" "${opts[@]}" tests/most_fallback.cpp src/{channels,units,obd,hsfz,hsfz_link,defs,dme}.cpp \
    "${bridge[@]}" -o build/test-most
build/test-most
