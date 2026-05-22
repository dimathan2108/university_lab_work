primitive POS_Circuit(O,A,B,C);
    output O;
    input  A,B,C;
    // Truth table for f(A,B,C)=Π(0,4) //
    table
    //  A   B   C       O   //
        0   0   0   :   0;
        0   0   1   :   1;
        0   1   0   :   1;
        0   1   1   :   1;
        1   0   0   :   0;
        1   0   1   :   1;
        1   1   0   :   1;
        1   1   1   :   1;
    endtable
endprimitive

module POS_Circuit1(A,B,C,O);

    output O;
    input  A,B,C;

    POS_Circuit (O,A,B,C);
endmodule