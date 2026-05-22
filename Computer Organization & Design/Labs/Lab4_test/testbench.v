// Define top-level testbench
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// Top level has no inputs or outputs
// It only needs to instantiate CPU, Drive the inputs to CPU (clock, reset)
// and monitor the outputs. This is what all testbenches do

`timescale 1ns/1ps
`define clock_period 4
`include"library.v"

module cpu_tb;

reg       clock, reset;    // Clock and reset signals
reg   [4:0] raA, raB, wa;
reg         wen;
reg [31:0] wd;
reg [31:0] inA, inB;
reg [3:0] op;

wire [31:0] out;
wire zero;
wire  [31:0] rdA, rdB;
integer i;

// Instantiate regfile module
RegFile regs(.clock(clock), .reset(reset), .raA(raA), .raB(raB), .wa(wa), .wen(wen), .wd(out), .rdA(rdA), .rdB(rdB));

// YOU ALSO NEED TO INSTATIATE THE ALU HERE 
ALU my_alu (.out(out), .zero(zero), .inA(rdA), .inB(rdB), .op(op));
defparam my_alu.N = 32;

initial begin  // Ta statements apo ayto to begin mexri to "end" einai seiriaka
   $dumpfile ("library.vcd");
   $dumpvars (0, cpu_tb);

  // Initialize the module
   clock = 1'b0;       
   reset = 1'b0;  // Apply reset for a few cycles
   #(4.25*`clock_period) reset = 1'b1; wen = 1;
   
   // Force initialization of the Register File
   for (i = 0; i < 32; i = i+1) begin
      regs.all_registers[i] = i;
      #(2*`clock_period);   // Note that always R0 = 0 in MIPS   
   end

  // Now apply some inputs. 
  // You SHOULD EXTEND this part of the code with extra inputs

  //Regfile testing
   raA = 32'h1; raB = 32'h13; 
#(2*`clock_period)  
  raA = 32'hA; raB = 32'h1F;
#(2*`clock_period)
  wa = 32'h0A; wd = 32'hAA; wen = 1'b1;
   
   //CPU testing
  //test addition
#(2*`clock_period)
   raA = 9;
   raB = 13;
   wa = 20;
   op = 2;
   #(2*`clock_period) $display ("Register %d: %d", wa, regs.all_registers[wa]);

   //test subtraction
#(2*`clock_period)
   raA = 7;
   raB = 5;
   wa = 8;
   op = 6;
   #(2*`clock_period) $display ("Register %d: %d", wa, regs.all_registers[wa]);

   //test comparison
#(2*`clock_period)
   raA = 13;
   raB = 3;
   wa = 1;
   op = 7;
   #(2*`clock_period) $display ("Register %d: %d", wa, regs.all_registers[wa]);

   //test bitwise operations
#(2*`clock_period)
   raA = 14;
   raB = 2;
   wa = 2;
   op = 1;
   #(2*`clock_period) $display ("Register %d: %b", wa, regs.all_registers[wa]);

//test reset signal
#(2*`clock_period) reset = 1'b0;
   for (i = 1; i < 32; i = i+1) begin
      $display ("Register %d: %d", i, regs.all_registers[i]);
      #(2*`clock_period);
   end
#(2*`clock_period)  $finish;
end


// Generate clock by inverting the signal every half of clock period
always 
   #(`clock_period / 2) clock = ~clock;  
   
endmodule
