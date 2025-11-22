# Simulation Notes

- The `verilator_fallback/sim_server` provides a minimal TCP-based BAR emulation.
- For a richer RTL simulation, install Verilator and expand `verilator_fallback/Makefile` to compile `rtl/top.sv` with a C++ wrapper that bridges to the TCP server or directly opens a socket.
- TODO: Provide a DPI-C bridge to interact between Verilog and C++ for cycle-accurate behavior.
