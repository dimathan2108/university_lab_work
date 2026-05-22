module Which_gate_is (A,B,E);
    input A,B;
    output E;
    wire w1,w2,w3;

    nand (w1,A,B);
    nand (w2,A,w1);
    nand (w3,B,w1);
    nand (E,w2,w3);
endmodule


module t_Which_gate_is;
    reg A,B;
    wire E;

Which_gate_is dut (A,B,E);

initial 
    begin
        $dumpfile("lab04.vcd");
        $dumpvars(0,t_Which_gate_is);
                A=1'b0; B=1'b0;
            #30 A=1'b0; B=1'b1;
            #30 A=1'b1; B=1'b0;
            #30 A=1'b1; B=1'b1;
    end

initial $monitor("A = %b, B = %b, E = %b", A,B,E);

endmodule