module D_FF  (Q,D,CLK,reset);
    output reg Q;
    input D,CLK,reset;

    always @ (posedge CLK, posedge reset) begin
        if (reset == 1) begin
            Q <= 0;
        end
        else begin
            case (D)
            1'b0: Q <= 0;
            1'b1: Q <= 1;
            endcase
        end
    end
endmodule