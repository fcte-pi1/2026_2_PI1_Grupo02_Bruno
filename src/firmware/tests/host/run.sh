#!/usr/bin/env bash
set -eu

test_dir=$(cd -- "$(dirname -- "$0")" && pwd)
firmware_dir=$(cd -- "$test_dir/../.." && pwd)
build_dir=$(mktemp -d)
trap 'rm -rf -- "$build_dir"' EXIT

"${CXX:-g++}" -std=c++17 -Wall -Wextra -Werror -I "$test_dir" -I "$firmware_dir" -x c++ \
  "$firmware_dir/ratocego.ino" "$firmware_dir/controlador.cpp" "$firmware_dir/sensores.cpp" \
  "$firmware_dir/odometria.cpp" "$test_dir/firmware_test.cpp" -o "$build_dir/firmware_test"
"$build_dir/firmware_test"
