# Architecture Overview

ASCII diagram (host <-> PCIe BAR <-> DMA Engine <-> Data Processor)
```
[Host App] <--TCP(sim)-- [Simulated FPGA BAR region]
                             |
                          DMA Engine (rtl/dma_engine.sv)
                             |
                          Data Processor (rtl/data_processor.sv)
                             |
                          Output BAR region
```

Register map (in bytes):
- 0x00 START (write 1 to start)
- 0x04 LENGTH (words)
- 0x08 STATUS (bit0 busy, bit31 done)
- 0x0C ERROR_CODE
- 0x10 CYCLE_COUNTER

Notes: The simulation uses a TCP socket to emulate BAR access. Replace sim_backend with a real PCIe BAR mmap backend for hardware use.
