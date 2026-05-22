module Expression_4_1(A,B,C,F);
    input A,B,C;
    output F;
    wire w1,w2;

    and #30 (w1,A,B);
    not #10 (w2,C);
    or #20 (F,w1,w2);
endmodule

module Expression_4_2(A,B,C,D,E,F);
    input A,B,C,D,E;
    output F;
    wire w1,w2,w3,w4;

    nor #40 (w1,A,E);
    and #30 (w2,w1,D);
    not #10 (w3,C);
    and #30 (w4,w3,B);
    or #20 (F,w2,w4);
endmodule

module Expression_4_3(A,B,C,D,F);
    input A,B,C,D;
    output F;
    wire w1,w2;

    nand #40 (w1,A,D);
    nor #40 (w2,B,C);
    or #20 (F,w1,w2);
endmodule