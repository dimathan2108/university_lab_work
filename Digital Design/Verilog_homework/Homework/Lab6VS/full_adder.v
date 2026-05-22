`include "half_adder.v"

module full_adder (S,C,A,B,C1);
    output S,C;
    input A,B,C1;
    wire S1,C2,C3;
    
    half_adder C_second(S1,C1,A,B);
    half_adder C_third(S,C2,S1,C1);
    or (C,C2,C3);
endmodule

