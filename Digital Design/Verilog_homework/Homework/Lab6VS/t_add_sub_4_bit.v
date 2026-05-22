`include "add_sub_4_bit.v"

module t_add_sub_4_bit;
    wire[3:0] S;
    wire C;
    reg[3:0] A,B;
    reg M;

    add_sub_4_bit dut(S,C,A,B,M);
    initial 
        begin
            $dumpfile("lab06.vcd");
            $dumpvars(0, t_add_sub_4_bit);
            #10 A=4'b1000; B=4'b0100; M=0;
            #40 A=4'b1100; B=4'b1000; M=1;
        end
    initial 
        begin
        $monitor("A = %b, B = %b, M = %b, S = %b, C = %b", A,B,M,S,C);
        end
endmodule