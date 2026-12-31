#!/bin/sh
set -eu

cd "$(dirname "$0")/.."
case ${1-} in
    ''|--play|--check) ;;
    *) echo 'Usage: client/build.sh [--play|--check]' >&2; exit 2 ;;
esac

build=out/build-client
app=out/client/SkyRace.app
cmake -S client -B "$build" -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_DEPLOYMENT_TARGET=14.0 -DBUILD_TESTING=ON
if [ "${1-}" = --check ]; then
    cmake --build "$build" --config Release --parallel 6
    codesign --verify --strict "$app"
    ctest --test-dir "$build" -C Release --output-on-failure --no-tests=error
    game=$app/Contents/MacOS/SkyRace
    pilot=$(uuidgen)
    for mode in menu smoke race cave rivals reload abandon ghost; do
        "$game" "--$mode" "$pilot"
    done
    workshop=$(uuidgen)
    "$game" --features "$workshop"
    "$game" --saved "$workshop"
else
    cmake --build "$build" --config Release --target SkyRace --parallel 6
    if [ "${1-}" = --play ]; then
        open "$app"
    fi
fi
