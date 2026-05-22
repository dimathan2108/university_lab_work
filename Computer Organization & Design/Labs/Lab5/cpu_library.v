// This file contains library modules to be used in your design. 

`include "constants.h"
`timescale 1ns/1ps

//CPU that executes R and I format MIPS instructions (single-cycle)
module CPU_R_I (input clock, input reset);
    wire [31:0] current_PC, PC_new, new_value, branch_adder_result;
    wire zero, branch_check;
    wire [31:0] instruction;
    wire [31:0] immediate_value, branch_adder_imm_value;
    wire [4:0] write_address;
    wire [31:0] wd;
    wire [31:0] rdA, rdB;
    wire [31:0] ALUin, ALUresult;
    wire [3:0] operation;
    wire [31:0] memory_data;

    //Datapath control
    wire reg_destination, branch_beq, branch_bne, mem_read, mem_to_reg, mem_write, ALUsrc, reg_write;
    wire [1:0] ALUop;
    datapath_control control_unit (.opcode_instr(instruction[31:26]),
                                .reg_destination(reg_destination),
                                .branch_beq (branch_beq),
                                .branch_bne (branch_bne),
                                .mem_read(mem_read),
                                .mem_to_reg(mem_to_reg),
                                .mem_write(mem_write),
                                .ALUsrc(ALUsrc),
                                .reg_write(reg_write),
                                .ALUop (ALUop));

    //Load next instruction submodules
    basic_PC program_counter (.clock (clock), .reset (reset), .PC_new (PC_new), .current_PC (current_PC));
    Memory IMem (.clock(clock), .reset(reset), .ren(1'b1), .wen(1'b0), .din(32'bx), .addr(current_PC), .dout(instruction));

    //Access regfile appropriately
    bits_5_mux mux0_regaddr (.sel (reg_destination), .first_option(instruction[20:16]), .second_option(instruction[15:11]), .result (write_address));
    RegFile regs (.clock(clock), 
                .reset (reset), 
                .raA(instruction[25:21]), 
                .raB(instruction[20:16]), 
                .wa(write_address), 
                .wen(reg_write), 
                .wd(wd), 
                .rdA(rdA), 
                .rdB(rdB));

    //ALU related submodules, control ALU appropriately
    defparam alu.N = 32;
    bits_32_mux mux1_ALUin (.sel (ALUsrc), .first_option (rdB), .second_option(immediate_value), .result(ALUin));
    ALU_control  alu_control(.ALUop(ALUop), .funct(instruction[5:0]), .ALUcntrl(operation));
    ALU alu(.out(ALUresult), .zero (zero), .inA(rdA), .inB(ALUin), .op(operation));

    //Main memory submodules
    Memory main_mem (.clock(clock), .reset(reset), .ren(mem_read), .wen(mem_write), .addr(ALUresult), .din(rdB), .dout(memory_data));
    bits_32_mux mux2_memory (.sel (mem_to_reg), .first_option(ALUresult), .second_option(memory_data), .result(wd));

    //PC-addition related submodules, used for branch commands as well
    PC_adder increment_PC (.old_value (current_PC), .new_value (new_value));
    sign_extension fill_32_bits (.before_extend(instruction[15:0]), .after_extend(immediate_value));
    mult_by_four sll(.old_num (immediate_value), .new_num(branch_adder_imm_value));
    adder_32_bits PC_branch_adder (.num1 (new_value), .num2 (branch_adder_imm_value), .result (branch_adder_result));
    check_branch set_branch_condition (.branch_beq (branch_beq), .branch_bne (branch_bne), .zero (zero), .checked_branch(branch_check));
    bits_32_mux mux3_branch (.sel (branch_check), .first_option(new_value), .second_option(branch_adder_result), .result(PC_new));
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
  integer k;

  reg [31:0] all_registers [0:31];

  assign rdA = all_registers [raA];
  assign rdB = all_registers [raB];

  always @ (negedge clock, negedge reset) begin
      if (!reset) begin
        for (k = 0; k < 32; k = k + 1) begin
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

// Memory (active 1024 words, from 10 address ).
// Read : enable ren, address addr, data dout
// Write: enable wen, address addr, data din.
module Memory (clock, reset, ren, wen, addr, din, dout);
  input         clock, reset;
  input         ren, wen;
  input  [31:0] addr, din;
  output [31:0] dout;

  reg [31:0] data[4095:0];
  wire [31:0] dout;

  always @(ren or wen)   // It does not correspond to hardware. Just for error detection
    if (ren & wen)
      $display ("\nMemory ERROR (time %0d): ren and wen both active!\n", $time);

  always @(posedge ren or posedge wen) begin // It does not correspond to hardware. Just for error detection
    if (addr[31:10] != 0)
      $display("Memory WARNING (time %0d): address msbs are not zero\n", $time);
  end  

  assign dout = ((wen==1'b0) && (ren==1'b1)) ? data[addr[9:0]] : 32'bx;  
  
  always @ (negedge clock)
  begin
    if ((reset) && (wen == 1'b1) && (ren==1'b0))
        data[addr[9:0]] = din;
  end
endmodule

// Module to control the data path. 
//                          Input: op, func of the instruction.
//                          *NOTE*: func decoding is done by a separate module, see below
//                          Output: all the control signals needed 
module datapath_control (input [5:0] opcode_instr,
                        output reg reg_destination,
                        output reg branch_beq,
                        output reg branch_bne,
                        output reg mem_read,
                        output reg mem_to_reg,
                        output reg [1:0] ALUop,
                        output reg mem_write,
                        output reg ALUsrc,
                        output reg reg_write);
    always @ (opcode_instr) begin
        if (opcode_instr == `R_FORMAT) begin 
            reg_destination = 1;
            branch_beq = 0;
            branch_bne = 0;
            mem_read = 0;
            mem_write = 0;
            mem_to_reg = 0;
            ALUop = 2'b10;
            ALUsrc = 0;
            reg_write = 1;
        end
        else if (opcode_instr == `ADDI) begin
            reg_destination = 0;
            branch_beq = 0;
            branch_bne = 0;            
            mem_read = 0;
            mem_write = 0;
            mem_to_reg = 0;
            ALUop = 2'b00; //signal ALU to do addition
            ALUsrc = 1;
            reg_write = 1;
        end
        else if ((opcode_instr == `LW) || (opcode_instr == `SW)) begin
            reg_destination = 0;
            branch_beq = 0;
            branch_bne = 0;
            if (opcode_instr == `LW) begin
                mem_read = 1; mem_write = 0; reg_write = 1;
            end
            else begin
                mem_read = 0; mem_write = 1; reg_write = 0;
            end
            mem_to_reg = 1;
            ALUop = 2'b00;
            ALUsrc = 1;
        end
        else if ((opcode_instr == `BEQ) || (opcode_instr == `BNE)) begin
            reg_destination = 0;
            if (opcode_instr == `BEQ) begin
              branch_beq = 1; branch_bne = 0;
            end
            else begin
              branch_beq = 0; branch_bne = 1;
            end
            mem_read = 0;
            mem_write = 0;
            mem_to_reg = 0;
            reg_write = 0;
            ALUsrc = 0;
            ALUop = 2'b01;  //signal ALU to do subtraction
        end
    end
endmodule

//Further decodes instruction opcode and funct to signal ALU to pass the appropriate result in datapath
module ALU_control (input [1:0] ALUop, input [5:0] funct, output reg [3:0]ALUcntrl);

  parameter AND = 4'b0000, 
            OR = 4'b0001,
            ADD = 4'b0010,
            SUB = 4'b0110,
            SLT = 4'b0111;

  always @ (ALUop, funct) begin
    //R-format
    if (ALUop == 2'b10) begin
        case (funct)
          6'b100000:    ALUcntrl = ADD; 
          6'b100010:    ALUcntrl = SUB; 
          6'b101010:    ALUcntrl = SLT; 
          6'b100100:    ALUcntrl = AND; 
          6'b100101:    ALUcntrl = OR;
          default: ALUcntrl = `NOP;
        endcase
    end
    //I-format
    else if (ALUop == 2'b00) ALUcntrl = ADD; //addi, lw/sw
    else if (ALUop == 2'b01) ALUcntrl = SUB; //beq,bne
  end  
endmodule

//Small module to help decide whether or not to branch during beq/bne instructions
module check_branch (input branch_beq, input branch_bne, input zero, output checked_branch);
  wire w1, w2, w3;

  and (w1, branch_beq, zero);
  not (w2, zero);
  and (w3, w2, branch_bne);
  or (checked_branch, w1, w3);
endmodule

//Simple 32-bit adder, used for branch commands with the program counter
module adder_32_bits (input [31:0] num1, input [31:0] num2, output [31:0] result);
  assign result = num1 + num2;
endmodule

//Multi-use 32bit mux to control datapath
module bits_32_mux (input sel, input [31:0] first_option, input [31:0] second_option, output [31:0] result);
  assign result = sel ? second_option : first_option;
endmodule

//Decide which register to write to from the instruction field, changes depending on R or I format instruction
module bits_5_mux (input sel, input [4:0] first_option, input [4:0] second_option, output [4:0] result);
  assign result = sel ? second_option : first_option;
endmodule

module sign_extension (input [15:0] before_extend, output [31:0] after_extend);
  assign after_extend = {{16{before_extend[15]}}, before_extend};
endmodule

module mult_by_four (input [31:0] old_num, output [31:0] new_num);
  assign new_num = old_num << 2;
endmodule