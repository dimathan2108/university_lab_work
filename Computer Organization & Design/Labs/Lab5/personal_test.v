`define clock_period 4

module test_cpu;
    reg clock, reset;
    reg [31:0] old_num;
    reg [15:0] before_extend;

    reg [3:0] num1, num2;
    wire [3:0] num3;

    wire [31:0] after_extend;
    wire [31:0] new_num;
    wire [31:0] result;

    adder_32_bits adder (num1, num2, num3);
    mult_by_two sll (old_num, new_num);
    extend_sign extension (before_extend, after_extend);

initial begin
    $dumpfile ("personal_test.vcd");
    $dumpvars (0, test_cpu);

    clock = 1'b0;       
    reset = 1'b0;  // Apply reset for a few cycles
    #(4.25*`clock_period) reset = 1'b1;
    num1 = 4'b0100;
    num2 = 4'b1101;
    #2 $display ("%b %b %b", num1, num2, num3);

    #(10*`clock_period);
    $finish;
end
always 
   #(`clock_period / 2) clock = ~clock;
endmodule


module mult_by_two (input [31:0] old_num, output [31:0] new_num);
    assign new_num = old_num << 1;
endmodule

module extend_sign (input [15:0] before_extend, output [31:0] after_extend);
    assign after_extend = {{16{before_extend[15]}}, before_extend};
endmodule

module adder_32_bits (input [3:0] num1, input [3:0] num2, output [3:0] result);
    assign result = num1 + num2;
endmodule