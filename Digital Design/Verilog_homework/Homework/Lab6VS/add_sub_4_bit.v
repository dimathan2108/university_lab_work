`include "full_adder.v"

module add_sub_4_bit(S,C,A,B,M);
    input[3:0] A,B;
    input M;
    output C;
    output[3:0] S;
    wire C1,C2,C3;
    wire B_out0, B_out1, B_out2, B_out3;

    xor (B_out0, B[0], M), (B_out1, B[1], M), (B_out2, B[2], M), (B_out3, B[3], M);
    full_adder FA1(S[0], C1, A[0], B_out0, M);
    full_adder FA2(S[1], C2, A[1], B_out1, C1);
    full_adder FA3(S[2], C3, A[2], B_out2, C2);
    full_adder FA4(S[3], C, A[3], B_out3, C3);
endmodule