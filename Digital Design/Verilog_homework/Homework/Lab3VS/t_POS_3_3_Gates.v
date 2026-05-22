module POS_Circuit_Gates (A,B,C,O);
    input A,B,C;
    output O;
    wire w1,w2,w3;

    not G1(w1,A);
    or  G2(w2,w1,B,C);
    or  G3(w3,A,B,C);
    and G4(O,w2,w3);
endmodule


module t_POS_Circuit_Gates;
    wire O;
    reg  A,B,C;

POS_Circuit_Gates dut(A,B,C,O);

initial 
    begin
        $dumpfile("lab03.vcd");
        $dumpvars(0,t_POS_Circuit_Gates);
         A=1'b0; B=1'b0; C=1'b0;
    #100 A=1'b0; B=1'b0; C=1'b1;
    #100 A=1'b0; B=1'b1; C=1'b0;
    #100 A=1'b0; B=1'b1; C=1'b1;
    #100 A=1'b1; B=1'b0; C=1'b0;
    #100 A=1'b1; B=1'b0; C=1'b1;
    #100 A=1'b1; B=1'b1; C=1'b0;
    #100 A=1'b1; B=1'b1; C=1'b1;
    end

initial $monitor("A = %b, B = %b, C = %b, O = %b", A, B, C, O);

endmodule
