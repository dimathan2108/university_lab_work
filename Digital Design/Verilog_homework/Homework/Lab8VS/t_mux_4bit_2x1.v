module mux_4bit_2x1 (out, a , b , sel);
    output[3:0] out;
    input [3:0] a, b;
    input sel;

    assign  out[0] = (!sel && a[0]) || (sel && b[0]),
            out[1] = (!sel && a[1]) || (sel && b[1]),
            out[2] = (!sel && a[2]) || (sel && b[2]),
            out[3] = (!sel && a[3]) || (sel && b[3]);
endmodule

module t_mux_4bit_2x1;
    wire [3:0] out;
    reg [3:0] a, b;
    reg sel;

    mux_4bit_2x1 dut(out, a , b, sel);

    initial begin
        $dumpfile("lab08.vcd");
        $dumpvars(0, t_mux_4bit_2x1);

        #10 a = 4'b0011;
            b = 4'b1100;
        #10 sel = 0;
        #10 sel = 1;
        #10 $finish;
    end

    initial $monitor(" A = %b, B = %b, sel = %b, out = %b", a, b, sel, out);
endmodule
