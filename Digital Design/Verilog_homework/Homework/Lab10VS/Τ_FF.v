`include"D_FF.v"

module T_FF (Q,T,CLK,reset);
    inout Q;
    input T,CLK,reset;
    wire w1;

    D_FF D1 (Q, w1, CLK, reset);
    xor (w1, T, Q);
endmodule