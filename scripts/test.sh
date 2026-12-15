#!/usr/bin/env bash
# Build and run the unit tests.
#   ./scripts/test.sh            run every unlocked test
#   ./scripts/test.sh 5          run only Quest 5's tests
#   ./scripts/test.sh --watch 5  run them again on every save
# Uses its own build folder with memory and undefined-behaviour checks turned on.
set -uo pipefail
cd "$(dirname "$0")/.."

if [[ "${1:-}" == "--watch" ]]; then
    shift
    exec watchexec --restart --clear --watch src --watch include --watch tests \
        --watch CMakeLists.txt -- ./scripts/test.sh "$@"
fi

pattern="quest"
if [[ -n "${1:-}" ]]; then
    if ! [[ "$1" =~ ^[0-9]{1,2}$ ]]; then
        echo "Usage: $0 [--watch] [quest number]" >&2
        exit 2
    fi
    pattern="quest$(printf '%02d' "$((10#$1))")"
fi

out=build/tests
if ! config=$(cmake -S . -B "$out" -G Ninja -DCMAKE_BUILD_TYPE=Debug \
        -DVOXEL_TESTS=ON -DVOXEL_SANITIZE=ON 2>&1); then
    echo "$config"
    exit 1
fi
echo "$config" | grep -F "[locked] $pattern" | sed 's/^-- //'

targets=$(ctest --test-dir "$out" -N -R "^$pattern" | sed -n 's/.*Test *#[0-9]*: //p')
if [[ -z "$targets" ]]; then
    echo "No unlocked tests to run. Create the header named above to unlock one."
    exit 0
fi

# -k 0 keeps going, so a quest that doesn't compile can't hide the others' results
# shellcheck disable=SC2086
cmake --build "$out" --target $targets -- -k 0
built=$?
ctest --test-dir "$out" -R "^$pattern" --output-on-failure
tested=$?
[[ $built -eq 0 && $tested -eq 0 ]]
