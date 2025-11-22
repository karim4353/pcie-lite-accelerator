// data_processor.sv - simple parameterizable processing unit
// Default operation: XOR mask (32-bit). Additional modules (checksum, RLE-lite) would be optional.

module data_processor #(
    parameter DATA_WIDTH = 32,
    parameter XOR_MASK = 32'hA5A5A5A5
)(
    input  logic clk,
    input  logic rst_n,
    input  logic valid_in,
    input  logic [DATA_WIDTH-1:0] data_in,
    output logic ready_in,
    output logic valid_out,
    output logic [DATA_WIDTH-1:0] data_out
);

    assign ready_in = 1'b1;
    assign valid_out = valid_in;
    assign data_out = data_in ^ XOR_MASK;

endmodule
