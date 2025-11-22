// control_regs.sv - memory-mapped control/status register definitions
// Registers (offsets are illustrative):
// 0x00 START (write 1 to start)
// 0x04 LENGTH (words)
// 0x08 STATUS (bit0 = busy, bit1 = error, bit31 = done)
// 0x0C ERROR_CODE
// 0x10 CYCLE_COUNTER (optional)
//
// TODO: Map these to PCIe BAR offsets when integrating with real endpoint.

package regpkg;
    localparam reg START_OFF = 32'h00;
    localparam reg LENGTH_OFF = 32'h04;
    localparam reg STATUS_OFF = 32'h08;
    localparam reg ERROR_OFF  = 32'h0C;
    localparam reg CYCLE_OFF  = 32'h10;
endpackage
