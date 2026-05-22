`include "constants.h"

/************** Main control in ID pipe stage  *************/
module control_main(output reg RegDst,
                output reg Branch_eq,
                output reg Branch_ne,
                output reg Jump,  
                output reg MemRead,
                output reg MemWrite,  
                output reg MemToReg,
                output reg ALUSrc,  
                output reg RegWrite,  
                output reg [1:0] ALUcntrl,  
                input [5:0] opcode);

  always @(*) 
   begin
     case (opcode)
      `R_FORMAT: 
      /* TO FILL IN: The control signal values in each and every case */
          begin 
            RegDst = 1'b1;
            MemRead = 1'b0;
            MemWrite = 1'b0;
            MemToReg = 1'b0;
            ALUSrc = 1'b0; 
            RegWrite = 1'b1;
            Branch_eq = 1'b0;
            Branch_ne = 1'b0;
            Jump = 1'b0;  
            ALUcntrl  =  2'b10;        
          end
       `LW :   
           begin 
            RegDst = 1'b0;
            MemRead = 1'b1;
            MemWrite = 1'b0;
            MemToReg = 1'b1;
            ALUSrc = 1'b1;
            RegWrite = 1'b1;
            Branch_eq = 1'b0;
            Branch_ne = 1'b0;
            Jump = 1'b0;  
            ALUcntrl  =  2'b00;
           end
        `SW :   
           begin 
            RegDst = 1'bx;
            MemRead = 1'b0;
            MemWrite = 1'b1;
            MemToReg = 1'bx;
            ALUSrc = 1'b1;
            RegWrite = 1'b0;
            Branch_eq = 1'b0;
            Branch_ne = 1'b0;
            Jump = 1'b0;
            ALUcntrl  =  2'b00;
           end
        `BEQ :  
           begin 
            RegDst = 1'bx;
            MemRead = 1'b0;
            MemWrite = 1'b0;
            MemToReg = 1'bx;
            ALUSrc = 1'b0;
            RegWrite = 1'b0;
            Branch_eq = 1'b1;
            Branch_ne = 1'b0;
            Jump = 1'b0;  
            ALUcntrl  =  2'b01;            
           end
        `BNE :  
           begin 
            RegDst = 1'bx;
            MemRead = 1'b0;
            MemWrite = 1'b0;
            MemToReg = 1'bx;
            ALUSrc = 1'b0;
            RegWrite = 1'b0;
            Branch_eq = 1'b0;
            Branch_ne = 1'b1;
            Jump = 1'b0;   
            ALUcntrl  =  2'b01;            
           end
        `J :
            begin
            RegDst = 1'b0;
            MemRead = 1'b0;
            MemWrite = 1'b0;
            MemToReg = 1'b0;
            ALUSrc = 1'b0;
            RegWrite = 1'b0;
            Branch_eq = 1'b0;
            Branch_ne = 1'b0;
            Jump = 1'b1;   
            ALUcntrl  =  2'b00;              
            end
        `ADDI :
            begin
            RegDst = 1'b0;
            MemRead = 1'b0;
            MemWrite = 1'b0;
            MemToReg = 1'b0;
            ALUSrc = 1'b1;
            RegWrite = 1'b1;
            Branch_eq = 1'b0;
            Branch_ne = 1'b0;
            Jump = 1'b0;  
            ALUcntrl  =  2'b00;              
            end
       default:
           begin
            RegDst = 1'b0;
            MemRead = 1'b0;
            MemWrite = 1'b0;
            MemToReg = 1'b0;
            ALUSrc = 1'b0;
            RegWrite = 1'b0;
            Branch_eq = 1'b0;
            Branch_ne = 1'b0;
            Jump = 1'b0;  
            ALUcntrl  =  2'b11;
           end
      endcase
    end // always
endmodule


/**************** Module for Bypass Detection in EX pipe stage goes here  *********/
// TO FILL IN: Module details 
module bypass (input IDEX_MemWrite,
              input EXMEM_RegWrite, 
              input [4:0] EXMEM_RegRd, 
              input MEMWB_RegWrite,
              input [4:0] MEMWB_RegRd,
              input [4:0] IDEX_RegRt,
              input [4:0] IDEX_RegRs,
              output reg [1:0] forwardA,
              output reg [1:0] forwardB);

    always @(*) begin
      //First ALUin forwarding
      if (EXMEM_RegWrite == 1'b1 && EXMEM_RegRd == IDEX_RegRs && EXMEM_RegRd != 5'b0) forwardA = 2'b10;
      else if (MEMWB_RegWrite == 1'b1 && MEMWB_RegRd == IDEX_RegRs && (EXMEM_RegRd != IDEX_RegRs || EXMEM_RegWrite == 1'b0) && MEMWB_RegRd != 5'b0) forwardA = 2'b01;
      else forwardA = 2'b00;
      //Second ALUin forwarding and SW data forwarding
      if ((EXMEM_RegWrite == 1'b1 || IDEX_MemWrite == 1'b1) && EXMEM_RegRd == IDEX_RegRt && EXMEM_RegRd != 5'b0) forwardB = 2'b10;
      else if ((MEMWB_RegWrite == 1'b1 || IDEX_MemWrite == 1'b1) && MEMWB_RegRd == IDEX_RegRt && (EXMEM_RegRd != IDEX_RegRt || EXMEM_RegWrite == 1'b0) && MEMWB_RegRd != 5'b0) forwardB = 2'b01;
      else forwardB = 2'b00;
    end
endmodule
                       

/**************** Module for Stall Detection in ID pipe stage goes here  *********/
// TO FILL IN: Module details 
module stall_flush (input IDEX_MemRead,
              input [5:0] instr,
              input branch_eq, input branch_ne,
              input IDEX_branch_eq, input IDEX_branch_ne,
              input jump,
              input branch,
              input [4:0] IDEX_RegRt,
              input [9:0] IFID_instr,
              output reg PCwrite,
              output reg IFIDwrite,
              output reg bubble_ifid,
              output reg bubble_idex,
              output reg bubble_exmem);

    always @ (*) begin
      if ((IDEX_MemRead == 1'b1 && (IDEX_RegRt == IFID_instr[9:5] || IDEX_RegRt == IFID_instr [4:0])) && jump == 1'b0 && branch == 1'b0) begin
        PCwrite = 1'b0; //stall PC counter
        IFIDwrite = 1'b0; //stall IFID pipeline
        bubble_ifid = 1'b0;
        bubble_idex = 1'b1; //flush pipelines on high signal
        bubble_exmem = 1'b0;
      end
      else if (jump == 1'b1) begin
        PCwrite = 1'b1;
        IFIDwrite = 1'b0;
        bubble_ifid = 1'b1; //flush the one instruction in IF stage
        bubble_idex = 1'b0;
        bubble_exmem = 1'b0;
      end
      else if (branch == 1'b1) begin
        PCwrite = 1'b1;
        IFIDwrite = 1'b0;
        bubble_ifid = 1'b1; //flush the three instructions in IF,ID,EX stages if jump in MEM stage was taken
        bubble_idex = 1'b1;
        bubble_exmem = 1'b1;
      end
      else if (instr == `J && (branch_eq == 1'b1 || branch_ne == 1'b1 || IDEX_branch_eq == 1'b1 || IDEX_branch_ne == 1'b1)) begin
        PCwrite = 1'b0; 
        IFIDwrite = 1'b0; 
        bubble_ifid = 1'b1; //stall and flush IFID pipeline, wait for branch instruction result at MEM stage
        bubble_idex = 1'b0;
        bubble_exmem = 1'b0;
      end
      else begin
        PCwrite = 1'b1;
        IFIDwrite = 1'b1;
        bubble_ifid = 1'b0;
        bubble_idex = 1'b0;
        bubble_exmem = 1'b0;
      end
    end
endmodule
                       
/************** control for ALU control in EX pipe stage  *************/
module control_alu(output reg [3:0] ALUOp,                  
               input [1:0] ALUcntrl,
               input [5:0] func);

  always @(ALUcntrl or func)  
    begin
      case (ALUcntrl)
        2'b10: 
           begin
             case (func)
              6'b100000: ALUOp  = 4'b0010; // add
              6'b100010: ALUOp = 4'b0110; // sub
              6'b000000: ALUOp = 4'b0011; // sll
              6'b000100: ALUOp = 4'b0100; // sllv
              6'b100100: ALUOp = 4'b0000; // and
              6'b100101: ALUOp = 4'b0001; // or
              6'b100110: ALUOp = 4'b1011; // xor
              6'b100111: ALUOp = 4'b1100; // nor
              6'b101010: ALUOp = 4'b0111; // slt
              default: ALUOp = 4'b0000;       
             endcase 
          end   
        2'b00: 
              ALUOp  = 4'b0010; // add
        2'b01: 
              ALUOp = 4'b0110; // sub
        default:
              ALUOp = 4'b0000;
     endcase
    end
endmodule
