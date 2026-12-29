#!/bin/bash
# Runs the Rust, C and C++ tests against a two-node UnetStack simulation.
#
# usage: UNET_HOME=<folder of UnetStack> test/run.sh

DIR="$(cd "$(dirname "$0")" && pwd)"
if [ -z "$UNET_HOME" ]; then
  echo "set UNET_HOME to the folder of UnetStack"
  exit 1
fi

"$DIR/sim.sh" start "$UNET_HOME" || exit 1
trap '"$DIR/sim.sh" stop' EXIT
export UNET_TEST_PORT=1101

failed=0
(cd "$DIR/.." && cargo test -p unetsocket) || failed=1
make -C "$DIR/../unetsocket-c" test || failed=1
exit $failed
