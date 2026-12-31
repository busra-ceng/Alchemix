#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")" && pwd)"
cmake -S "$ROOT" -B "$ROOT/build" -DBUILD_TESTING=ON
cmake --build "$ROOT/build" -j2
ctest --test-dir "$ROOT/build" --output-on-failure
