# FPGA-Based PCIe-Lite Data Accelerator — Starter Demo

**Quick summary:** reproducible simulation-first demo that implements a simplified PCIe-like DMA accelerator on "FPGA" (simulated) and a host-side C++ driver + Python tooling for testing, profiling and debugging.

Quickstart (5–10 minutes)
1. Unzip the package and `cd pcie-lite-accelerator`.
2. Make demo script executable:
   ```bash
   chmod +x tools/run_demo.sh
   ```
3. Run the quick demo (builds simulation and host app then runs):
   ```bash
   ./tools/run_demo.sh --quick
   ```

What to expect
- A Verilator-friendly RTL scaffold in `rtl/` (pure SystemVerilog source, no vendor IP).
- A simulation fallback under `verilator_fallback/` that will run even if Verilator is not installed (it compiles a C++ simulation server that exposes a TCP socket simulating the FPGA BAR interface).
- A host C++ app (`software/`) with two backends: `sim_backend` (TCP socket for demo) and `hw_backend` (placeholder for real PCIe BAR mmap/driver code).
- Python analysis and automation in `python/` to drive experiments and produce plots in `out/`.

Notes & TODOs (short)
- This repo is **simulation-first**. Replace `sim_backend` with `hw_backend` and follow `docs/hardware_notes.md` to move to a real FPGA with vendor PCIe core.
- **TODO** lines mark vendor-specific or board-specific integration points (Quartus/Vivado flows, kernel drivers, physical DMA mapping).

License: MIT — see `LICENSE`

