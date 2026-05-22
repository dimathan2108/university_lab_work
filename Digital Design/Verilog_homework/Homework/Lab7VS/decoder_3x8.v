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
    

    