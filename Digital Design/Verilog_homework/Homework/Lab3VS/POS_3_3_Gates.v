module POS_Circuit_Gates(A,B,C,O);
    input A,B,C;
    output O;
    wire w1,w2,w3;

    not G1(w1,A);
    or G2(w2,w1,B,C);
    or G3(w3,A,B,C);
    and G4(O,w2,w3);
endmodule