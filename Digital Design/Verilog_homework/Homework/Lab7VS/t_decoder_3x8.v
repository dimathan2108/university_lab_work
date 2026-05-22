module decoder_3x8 (OUT, IN, E);
    input [2:0] IN;
    input E;
    output [7:0] OUT;

    assign  OUT[0] = E && ((!IN[0]) && (!IN[1]) && (!IN[2])),
            OUT[1] = E && ((!IN[0]) && (!IN[1]) && (IN[2])),
            OUT[2] = E && ((!IN[0]) && (IN[1]) && (!IN[2])),
            OUT[3] = E && ((!IN[0]) && (IN[1]) && (IN[2])),
            OUT[4] = E && ((IN[0]) && (!IN[1]) && (!IN[2])),
            OUT[5] = E && ((IN[0]) && (!IN[1]) && (IN[2])),
            OUT[6] = E && ((IN[0]) && (IN[1]) && (!IN[2])),
            OUT[7] = E && ((IN[0]) && (IN[1]) && (IN[2]));
endmodule

module t_decoder_3x8;
    reg [2:0] IN;
    reg E;
    wire [7:0] OUT;

    decoder_3x8 dut(OUT, IN, E);

    initial 
        begin
            $dumpfile("lab07.vcd");
            $dumpvars(0, t_decoder_3x8);

            E = 1'b0;
            E = 1'b1;
            IN = 3'b000;
            repeat (7) #10 IN = IN + 1'b1;
        end

    initial $monitor("E = %b, IN = %b, OUT = %b", E, IN, OUT);
endmodule