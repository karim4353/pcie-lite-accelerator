#!/usr/bin/env bash
set -euo pipefail
ROOT="$(cd "$(dirname "$0")/.." && pwd)"
cd "$ROOT"
mkdir -p out out/plots
# create venv
python3 -m venv venv || true
. venv/bin/activate
pip install -r python/requirements.txt >/dev/null 2>&1 || true

# build software
mkdir -p software/build && pushd software/build >/dev/null
cmake .. >/dev/null
make -j2 >/dev/null || true
popd >/dev/null

# build sim server (fallback)
pushd verilator_fallback >/dev/null
make >/dev/null || true
./sim_server --port 9000 &
SIM_PID=$!
popd >/dev/null

# run host app in sim mode (quick by default)
./software/build/main -h 127.0.0.1 -p 9000 -q || true

# run analysis
python3 python/analyze_performance.py --input out/summary.csv --out out/plots/

# cleanup
kill $SIM_PID || true
echo "Demo complete. Outputs in ./out/"
