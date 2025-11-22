// rtl_simbench.sv - simple simulation testbench stub for Verilator
// This file can be expanded to instantiate top.sv and provide DPI or C++ interactions.
// For the quick demo, the verilator_fallback uses a C++ TCP server as an easier-to-run fallback.

`timescale 1ns/1ps
module tb_top;
    logic clk = 0;
    always #5 clk = ~clk;
    logic rst_n = 0;
    initial begin
        #20 rst_n = 1;
        #1000 $finish;
    end
    // TODO: instantiate top and connect signals
endmodule
