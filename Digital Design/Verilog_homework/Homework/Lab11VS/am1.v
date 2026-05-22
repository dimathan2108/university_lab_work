module am (out, y, in, clock, reset);
    output reg [3:0] out;
    output reg y;
    input in, clock, reset;
    reg [2:0] currentState, nextState;

    parameter   Num0 = 3'b000,
                Num3 = 3'b011,
                Num4 = 3'b100,
                Num5 = 3'b101,
                Num2 = 3'b010;

    always @ (in or currentState or posedge reset) begin //posedge reset in list because when signal goes from 0 to 1, FSM needs to work but neither sensitivity list is triggered
        nextState = 3'b000;
        if (~reset) begin
            out = 3'b000;
            y = 1'b0;
        end
        else begin
            if (in) begin
                case (currentState)
                Num0:   begin
                    nextState = Num3;
                    y = 1'b0;
                    out = 4'b0000;
                end 
                Num3:   begin
                    nextState = Num4;
                    out = 4'b0011;
                    y = 1'b0;
                end
                Num4:   begin
                    nextState = Num5;
                    out = 4'b0100;
                    y = 1'b1;
                end
                Num5:   begin
                    nextState = Num2;
                    out = 4'b0101;
                    y = 1'b0;
                end
                Num2:   begin
                    nextState = Num0;
                    out = 4'b0010;
                    y = 1'b1;
                end
                default: begin
                    out = 4'bxxxx;
                    y = 1'bx;
                    nextState = Num0;
                end
                endcase            
            end
        end
    end

    always @ (posedge clock,negedge reset) begin
        if (~reset) begin
            currentState <= Num0;
        end
        else begin
            if ((~in && clock)) begin
                currentState <= Num0;
                out <= 4'b0000;
                y <= 1'b0;
            end
            else currentState <= nextState;
        end
    end
endmodule

module tb_am;
    wire [3:0] out;
    wire y;
    reg in, clock, reset;

    am dut (out,y,in,clock,reset);

    always #5 clock <= ~clock;
    initial begin
        $dumpfile("lab11.vcd");
        $dumpvars(0, tb_am);

        #0  in <= 1'b0;
            clock <= 1'b0;
            reset <= 1'b1;
        #5  reset <= 1'b0;
        #5  reset <= 1'b1;
        #12 in <= 1'b1;
        #60 in <= 1'b0;
        #15 in <= 1'b1;
        #21 reset <= 1'b0;
        #10 reset <= 1'b1;
        #20 $finish;
    end
endmodule

