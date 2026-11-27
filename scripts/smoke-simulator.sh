#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
./scripts/build.sh simulator
device="${1:-booted}"
xcrun simctl install "$device" build/simulator/ReManga.app
result_log=$(mktemp)
trap 'rm -f "$result_log"' EXIT
if ! xcrun simctl launch --terminate-running-process --console "$device" ru.xitrix.remanga.nxkit --smoke > "$result_log" 2>&1; then
  cat "$result_log"
  exit 1
fi
cat "$result_log"
grep -q 'REMANGA_SMOKE PASS' "$result_log"
