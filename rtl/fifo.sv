// fifo.sv - simple parametrizable FIFO (synthesis-friendly)

module fifo #(
    parameter WIDTH = 32,
    parameter DEPTH = 256,
    parameter ADDR = 8
)(
    input  logic clk,
    input  logic rst_n,
    input  logic wr_en,
    input  logic rd_en,
    input  logic [WIDTH-1:0] din,
    output logic [WIDTH-1:0] dout,
    output logic full,
    output logic empty
);
    logic [WIDTH-1:0] mem [0:DEPTH-1];
    logic [ADDR-1:0] wr_ptr, rd_ptr;
    logic [ADDR:0] count;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            wr_ptr <= 0; rd_ptr <= 0; count <= 0;
        end else begin
            if (wr_en && !full) begin
                mem[wr_ptr] <= din;
                wr_ptr <= wr_ptr + 1;
                count <= count + 1;
            end
            if (rd_en && !empty) begin
                dout <= mem[rd_ptr];
                rd_ptr <= rd_ptr + 1;
                count <= count - 1;
            end
        end
    end

    assign full = (count == DEPTH);
    assign empty = (count == 0);

endmodule
