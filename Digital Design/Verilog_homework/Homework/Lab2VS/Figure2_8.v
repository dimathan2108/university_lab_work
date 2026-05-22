module Figure2_8(A,B,C,D);
    output D;
    input A,B,C;
    wire w1,w2;

    or  G1(w1,A,B);
    and G2(w2,B,C);
    and G3(D,w1,w2);
endmodule