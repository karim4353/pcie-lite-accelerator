# Hardware Bring-up Notes & TODOs

- TODO: Integrate vendor PCIe endpoint IP (Xilinx/Intel) on the FPGA fabric.
- TODO: Create board-specific .xdc/qsf files and constraints for FPGA I/O.
- Kernel driver hints:
  - Use `vfio` or `uio` to map device BAR into userspace.
  - Use `posix_memalign` + `mlock` for DMA buffers, and ensure cache coherency (flush/invalidate).
- DMA alignment: ensure 64/128B alignment per platform requirements.
- Safety: run initial bring-up at low speeds and validate memory map before enabling high throughput.
