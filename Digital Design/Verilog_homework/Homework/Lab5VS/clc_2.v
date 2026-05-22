module clc_2(F,A,B,C);
    output F;
    input A,B,C;
    wire w1,w2,w3,w4;

    not (w1,A), (w2,B), (w3,C);
    or (w4,w2,w3);
    and (F,w1,w4);
endmodule

module t_clc_2;
    wire F;
    reg A,B,C;

    clc_2 dut(F,A,B,C);
     initial
        begin
            $dumpfile("lab05.vcd");
            $dumpvars(0, t_clc_2);
                A=1'b0; B=1'b0; C=1'b0;
            #50 A=1'b0; B=1'b0; C=1'b1;
            #50 A=1'b0; B=1'b1; C=1'b0;
            #50 A=1'b0; B=1'b1; C=1'b1;
            #50 A=1'b1; B=1'b0; C=1'b0;
            #50 A=1'b1; B=1'b0; C=1'b1;
            #50 A=1'b1; B=1'b1; C=1'b0;
            #50 A=1'b1; B=1'b1; C=1'b1;
            #100;
        end
     initial 
        begin
         $monitor("A = %b , B = %b, C = %b, F = %b", A,B,C,F);
        end
endmodule