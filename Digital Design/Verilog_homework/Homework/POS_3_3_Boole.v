module POS_Circuit_Boole1 (A,B,C,O);
    output O;
    input  A,B,C;

    assign O = (A||B||C)&&(!A||B||C);
endmodule