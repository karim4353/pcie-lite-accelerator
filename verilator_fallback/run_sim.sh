#!/usr/bin/env bash
set -euo pipefail
# Lightweight runner: builds and runs the C++ TCP simulation server which emulates
# the FPGA BAR interface. The host connects to this server during simulation mode.
pushd "$(dirname "$0")" >/dev/null
make
./sim_server --port 9000
popd >/dev/null
