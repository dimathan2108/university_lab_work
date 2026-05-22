module mux_4bit_2x1 (out, a , b , sel);
    output[3:0] out;
    input [3:0] a, b;
    input sel;

    assign  out[0] = (!sel && a[0]) || (sel && b[0]),
            out[1] = (!sel && a[1]) || (sel && b[1]),
            out[2] = (!sel && a[2]) || (sel && b[2]),
            out[3] = (!sel && a[3]) || (sel && b[3]);
endmodule
            