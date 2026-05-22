// This file contains library modules to be used in your design. 

`include "constants.h"
`timescale 1ns/1ps

//CPU that executes R-format MIPS instructions
module CPU_R (input clock, input reset, output zero);
  wire [31:0] ALUout;
  wire [31:0] rdA, rdB;
  wire [31:0] instruction;
  wire [31:0] current_PC, new_value;
  wire reg_write;
  wire [3:0] ALUop;
  defparam alu.N = 32;

  ALU_control control_unit (.opcode(instruction[31:26]), .funct(instruction[5:0]), .ALUop(ALUop), .RegWrite(reg_write));
  ALU alu (.out(ALUout), .zero (zero), .inA(rdA), .inB(rdB), .op(ALUop));
  RegFile regs (.clock(clock), .reset (reset), .raA(instruction[25:21]), .raB(instruction[20:16]), .wa(instruction[15:11]), .wen(reg_write), .wd(ALUout), .rdA(rdA), .rdB(rdB));
  basic_PC PC (.clock (clock), .reset (reset), .PC_new(new_value), .current_PC(current_PC));
  PC_adder increment_PC (.old_value(current_PC), .new_value(new_value));
  instr_Memory IMemory (.addr(current_PC), .instruction(instruction));
endmodule

// Small ALU. 
//     Inputs: inA, inB, op. 
//     Output: out, zero
// Operations: bitwise and (op = 0)
//             bitwise or  (op = 1)
//             addition (op = 2)
//             subtraction (op = 6)
//             slt  (op = 7)
//             nor (op = 12)
module ALU (out, zero, inA, inB, op);
  parameter N = 8;
  output reg [N-1:0] out;
  output reg zero;
  input  [N-1:0] inA, inB;
  input    [3:0] op;

  parameter AND = 4'd0,
            OR  = 4'd1,
            ADD = 4'd2,
            SUB = 4'd6,
            SLT = 4'd7,
            NOR = 4'd12;
            
  always @ (op, inA, inB)
  begin
    case (op)
      AND:  out = inA & inB;
      OR:   out = inA | inB;
      ADD:  out = inA + inB;
      SUB:  out = inA - inB;
      SLT:  out = ((inA < inB) ? 1:0);
      NOR:  out = ~ (inA | inB);
      default:  out = 32'bX;
    endcase
    zero = ((!out) ? 1:0);
  end
endmodule

// Register File. Input ports: address raA, data rdA
//                            address raB, data rdB
//                Write port: address wa, data wd, enable wen.
module RegFile (clock, reset, raA, raB, wa, wen, wd, rdA, rdB);
  input clock,reset;
  input [4:0] raA,raB,wa;
  input [31:0] wd;
  input wen;
  output [31:0] rdA,rdB;

  reg [31:0] all_registers [0:31];

  assign rdA = all_registers [raA];
  assign rdB = all_registers [raB];

  always @ (negedge clock, negedge reset) begin
      if (!reset) begin
        for (integer k = 0; k < 32; k = k + 1) begin
          all_registers[k] <= 0;
        end
      end
      else begin
        if (wen) begin
          all_registers[wa] <= ((wa) ? wd : 0);
        end
    end
  end
endmodule

//Program counter to store instruction addresses
module basic_PC (input clock, input reset, input [31:0] PC_new, output reg [31:0]current_PC);

  always @ (posedge clock, negedge reset) begin
    if (!reset) begin
      current_PC <= 0;
    end
    else begin
      current_PC <= PC_new;
    end
  end

endmodule

module PC_adder (input [31:0] old_value, output reg [31:0] new_value);

  always @ (old_value) begin
    new_value <= old_value + 4;
  end
endmodule

//Program instructions loaded into this register set. Asynchronous read, read-only memory
module instr_Memory (addr, instruction);
  input  [31:0] addr;
  output [31:0] instruction;

  reg [31:0] data[4095:0];

  assign instruction = data[addr[9:0]];
endmodule

// Module to control the data path. 
//                          Input: op, func of the instruction
//                          Output: all the control signals needed 
module ALU_control (input [5:0]opcode, input [5:0]funct, output reg [3:0]ALUop, output RegWrite);

  parameter AND = 4'b0000, 
            OR = 4'b0001,
            ADD = 4'b0010,
            SUB = 4'b0110,
            SLT = 4'b0111;

  always @ (opcode, funct) begin
    case ({opcode, funct})
          12'b00000_100000:      ALUop = ADD; 
          12'b00000_100010:      ALUop = SUB; 
          12'b00000_101010:      ALUop = SLT; 
          12'b00000_100100:      ALUop = AND; 
          12'b00000_100101:      ALUop = OR; 
        default: ALUop = `NOP;
    endcase
  end

  assign RegWrite = 1;
endmodule