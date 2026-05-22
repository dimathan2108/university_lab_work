// Define top-level testbench
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// Top level has no inputs or outputs
// It only needs to instantiate CPU, Drive the inputs to CPU (clock, reset)
// and monitor the outputs. This is what all testbenches do

`include "constants.h"    // Header file with opcodes
`timescale 1ns/1ps
`include "cpu_library.v"
`define CLK_PERIOD 4
`define NUM_INSTR 12

module cpu_tb;
integer   i;
reg       clock, reset;    // Clock and reset signals

CPU_R_I cpu (.clock (clock), .reset (reset));

initial begin
  $dumpfile ("cpu_tb.vcd");
  $dumpvars (0, cpu_tb);
  for (i = 0; i < 32; i = i + 1) begin
    $dumpvars(0, cpu.regs.all_registers[i]);
  end

  // Initialize the module 
  clock = 1'b0;       
  reset = 1'b0;  // Apply reset for a few cycles
  #(3.75*`CLK_PERIOD) reset = 1'b1;
  
  for (i = 0; i < 32; i = i+1) begin
    cpu.regs.all_registers[i] = i;   // Note that R0 = 0 in MIPS
  end

  // Initialize Instruction Memory. 
  $readmemh("/Sxoli/2o_etos/Organwsh_HY/Labs/Lab5/program.hex", cpu.IMem.data);
  #(`NUM_INSTR*`CLK_PERIOD) $finish; //wait for program to be executed, single-cycle CPU so each command takes one clock period
end

//Generate clock signal
always 
  #(`CLK_PERIOD / 2) clock = ~clock;

endmodule
