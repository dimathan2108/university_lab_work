`timescale 1ns/1ps

// ALU Module. Inputs: inA, inB. Output: out. 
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

 // PLACE YOUR VERILOG CODE HERE
 parameter AND = 4'd0,
           OR  = 4'd1,
           ADD = 4'd2,
           SUB = 4'd6,
           SLT = 4'd7,
           NOR = 4'd12;

  always @ (op)
  begin
    case (op)
      AND:  out = inA & inB;
      OR:   out = inA | inB;
      ADD:  out = inA + inB;
      SUB:  out = inA - inB;
      SLT:  out = ((inA < inB) ? 1:0);
      NOR:  out = ~ (inA || inB);
      default:  out = 0;
    endcase
    zero = (!out) ? 1:0;
  end
endmodule

// Register File Module. Read ports: address raA, data rdA
//                            address raB, data rdB
//                Write port: address wa, data wd, enable wen.
module RegFile (clock, reset, raA, raB, wa, wd, wen, rdA, rdB);

 // PLACE YOUR VERILOG CODE HERE
 // Remember that the register file should be written at the negative edge of the input clock 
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
          all_registers[k] = 0;
        end
      end
      else begin
        if (wen) begin
          all_registers [wa] <= wd;
        end
      end
  end
endmodule

