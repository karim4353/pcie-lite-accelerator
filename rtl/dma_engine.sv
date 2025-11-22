// dma_engine.sv - simplified DMA FSM: IDLE -> READ -> PROCESS -> WRITE
// This module is a behavioral RTL model for simulation and reference only.
// TODO: Replace memory access & bus interface with real PCIe/AXI transactions for hardware.

module dma_engine #(
    parameter DATA_WIDTH = 32
)(
    input  logic clk,
    input  logic rst_n,
    // control interface
    input  logic start,
    input  logic [31:0] length,
    output logic done,
    output logic [31:0] error_code
);
    typedef enum logic [1:0] {S_IDLE, S_READ, S_PROCESS, S_WRITE} state_t;
    state_t state;
    logic [31:0] remaining;

    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            state <= S_IDLE;
            done <= 1'b0;
            remaining <= 32'd0;
            error_code <= 32'd0;
        end else begin
            case (state)
                S_IDLE: begin
                    done <= 1'b0;
                    if (start) begin
                        remaining <= length;
                        state <= S_READ;
                    end
                end
                S_READ: begin
                    // In real design: initiate bus read to source memory/BAR
                    if (remaining == 0) state <= S_PROCESS;
                    else state <= S_PROCESS;
                end
                S_PROCESS: begin
                    // Process happens here (invoke data_processor)
                    state <= S_WRITE;
                end
                S_WRITE: begin
                    // In real design: write back to destination via bus
                    if (remaining == 0) begin
                        done <= 1'b1;
                        state <= S_IDLE;
                    end else begin
                        remaining <= remaining - 1;
                        state <= S_READ;
                    end
                end
            endcase
        end
    end

endmodule
