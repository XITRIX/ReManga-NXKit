#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
cmake -S . -B build/tests -G Ninja -DREMANGA_MODEL_TESTS_ONLY=ON
cmake --build build/tests
ctest --test-dir build/tests --output-on-failure
