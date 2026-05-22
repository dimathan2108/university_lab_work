/***********************************************************************************************/
/*********************************  MIPS 5-stage pipeline implementation ***********************/
/***********************************************************************************************/
`include"library.v"
`include"control.v"

module cpu(input clock, input reset);
 reg [31:0] PC; 
 reg [31:0] IFID_PCplus4;
 reg [31:0] IFID_instr;
 reg [31:0] IDEX_rdA, IDEX_rdB, IDEX_signExtend;
 reg [4:0]  IDEX_instr_rt, IDEX_instr_rs, IDEX_instr_rd, IDEX_shamt;                            
 reg        IDEX_RegDst, IDEX_ALUSrc;
 reg [1:0]  IDEX_ALUcntrl;
 reg        IDEX_Branch_eq, IDEX_Branch_ne, IDEX_MemRead, IDEX_MemWrite; 
 reg        IDEX_MemToReg, IDEX_RegWrite;
 reg [31:0] IDEX_PCplus4;                
 reg [4:0]  EXMEM_RegWriteAddr, EXMEM_instr_rd; 
 reg [31:0] EXMEM_ALUOut;
 reg        EXMEM_Zero;
 reg [31:0] EXMEM_MemWriteData, EXMEM_branch_offset;
 reg        EXMEM_Branch_eq, EXMEM_Branch_ne, EXMEM_MemRead, EXMEM_MemWrite, EXMEM_RegWrite, EXMEM_MemToReg;
 reg [31:0] MEMWB_DMemOut;
 reg [4:0]  MEMWB_RegWriteAddr, MEMWB_instr_rd; 
 reg [31:0] MEMWB_ALUOut;
 reg        MEMWB_MemToReg, MEMWB_RegWrite;               
 wire [31:0] instr, ALUInA, ALUInB, ALUOut, rdA, rdB, signExtend, DMemOut, wRegData, PCIncr;
 wire Zero, RegDst, MemRead, MemWrite, MemToReg, ALUSrc, RegWrite, Branch_eq, Branch_ne;
 wire [5:0] opcode, func;
 wire [4:0] instr_rs, instr_rt, instr_rd, RegWriteAddr;
 wire [3:0] ALUOp;
 wire [1:0] ALUcntrl;
 wire [15:0] imm;
 wire [1:0] forwardA_sel, forwardB_sel;
 wire [31:0] forwardA_result, forwardB_result;
 wire [31:0] Imem_addr;
 wire [4:0] shamt;
 wire PCwrite, IFIDwrite, bubble_idex, bubble_ifid, bubble_exmem;
 wire [31:0] branch_imm, branch_offset; 
 wire PCSrc, br1, br2, br3; //brX wires to decide branch jump
 wire [31:0] jump_addr, jump_to;
 wire Jump;

/***************** Instruction Fetch Unit (IF)  ****************/
 always @(posedge clock or negedge reset)
  begin 
    if (reset == 1'b0)     
       PC <= -1;     
    else if (PC == -1)
       PC <= 0;
    else if (PCwrite == 1'b1) //stall if signal low
       PC <= (Jump == 1'b0) ? ((PCSrc == 1'b0) ? (PC + 4) : EXMEM_branch_offset) : jump_to;
  end

  // IFID pipeline register
 always @(posedge clock or negedge reset)
  begin 
    if (reset == 1'b0 || bubble_ifid == 1'b1) //flush 
      begin
       IFID_PCplus4 <= 32'b0;    
       IFID_instr <= 32'b0;
    end 
    else if (IFIDwrite == 1'b1) //stall if signal low
      begin
       IFID_PCplus4 <= PC + 32'd4;
       IFID_instr <= instr;
    end
  end


// TO FILL IN: Instantiate the Instruction Memory here 
  assign Imem_addr = PC >> 2;
Memory cpu_IMem (clock, reset, 1'b1, 1'b0, Imem_addr, 32'bx, instr);  
  

/***************** Instruction Decode Unit (ID)  ****************/
assign opcode = IFID_instr[31:26];
assign func = IFID_instr[5:0];
assign instr_rs = IFID_instr[25:21];
assign instr_rt = IFID_instr[20:16];
assign instr_rd = IFID_instr[15:11];
assign imm = IFID_instr[15:0];
assign shamt = IFID_instr [10:6];
assign signExtend = {{16{imm[15]}}, imm};

assign jump_addr = IFID_instr[25:0] << 2;
assign jump_to = {IFID_PCplus4[31:28], jump_addr};

// Register file
RegFile cpu_regs(clock, reset, instr_rs, instr_rt, MEMWB_RegWriteAddr, MEMWB_RegWrite, wRegData, rdA, rdB);

  // IDEX pipeline register
 always @(posedge clock or negedge reset)
  begin 
    if (reset == 1'b0 || bubble_idex == 1'b1)
      begin
       IDEX_rdA <= 32'b0;    
       IDEX_rdB <= 32'b0;
       IDEX_signExtend <= 32'b0;
       IDEX_instr_rd <= 5'b0;
       IDEX_instr_rs <= 5'b0;
       IDEX_instr_rt <= 5'b0;
       IDEX_shamt <= 5'b0;
       IDEX_RegDst <= 1'b0;
       IDEX_ALUcntrl <= 2'b0;
       IDEX_ALUSrc <= 1'b0;
       IDEX_Branch_eq <= 1'b0;
       IDEX_Branch_ne <= 1'b0;
       IDEX_MemRead <= 1'b0;
       IDEX_MemWrite <= 1'b0;
       IDEX_MemToReg <= 1'b0;                  
       IDEX_RegWrite <= 1'b0;
       IDEX_PCplus4 <= 32'b0;
    end 
    else 
      begin
       IDEX_rdA <= rdA;
       IDEX_rdB <= rdB;
       IDEX_signExtend <= signExtend;
       IDEX_instr_rd <= instr_rd;
       IDEX_instr_rs <= instr_rs;
       IDEX_instr_rt <= instr_rt;
       IDEX_shamt <= shamt;
       IDEX_RegDst <= RegDst;
       IDEX_ALUcntrl <= ALUcntrl;
       IDEX_ALUSrc <= ALUSrc;
       IDEX_Branch_eq <= Branch_eq;
       IDEX_Branch_ne <= Branch_ne;
       IDEX_MemRead <= MemRead;
       IDEX_MemWrite <= MemWrite;
       IDEX_MemToReg <= MemToReg;                  
       IDEX_RegWrite <= RegWrite;
       IDEX_PCplus4 <= IFID_PCplus4;
    end
  end

// Main Control Unit 
control_main control_main (RegDst,
                  Branch_eq,
                  Branch_ne,
                  Jump,
                  MemRead,
                  MemWrite,
                  MemToReg,
                  ALUSrc,
                  RegWrite,
                  ALUcntrl,
                  opcode);
                  
// TO FILL IN: Instantiation of Control Unit that generates stalls
stall_flush stalls_flushes (IDEX_MemRead,
                            instr[31:26],
                            Branch_eq, Branch_ne,
                            IDEX_Branch_eq, IDEX_Branch_ne,
                            Jump,
                            PCSrc, 
                            IDEX_instr_rt, 
                            IFID_instr[25:16], 
                            PCwrite, 
                            IFIDwrite, 
                            bubble_ifid, 
                            bubble_idex, 
                            bubble_exmem);
                           
/***************** Execution Unit (EX)  ****************/
assign ALUInA = forwardA_result;
assign ALUInB = (IDEX_ALUSrc == 1'b0) ? forwardB_result : IDEX_signExtend;  

//  ALU
ALU  #(32) cpu_alu(ALUOut, Zero, ALUInA, ALUInB, IDEX_shamt, ALUOp);

//Branch jump calculation
assign branch_imm = IDEX_signExtend << 2;
assign branch_offset = branch_imm + IDEX_PCplus4;

assign RegWriteAddr = (IDEX_RegDst==1'b0) ? IDEX_instr_rt : IDEX_instr_rd;

 // EXMEM pipeline register
 always @(posedge clock or negedge reset)
  begin 
    if (reset == 1'b0 || bubble_exmem == 1'b1)     
      begin
       EXMEM_ALUOut <= 32'b0;    
       EXMEM_RegWriteAddr <= 5'b0;
       EXMEM_MemWriteData <= 32'b0;
       EXMEM_Zero <= 1'b0;
       EXMEM_Branch_eq <= 1'b0;
       EXMEM_Branch_ne <= 1'b0;
       EXMEM_MemRead <= 1'b0;
       EXMEM_MemWrite <= 1'b0;
       EXMEM_MemToReg <= 1'b0;                  
       EXMEM_RegWrite <= 1'b0;
       EXMEM_branch_offset <= 32'b0;
      end 
    else 
      begin
       EXMEM_ALUOut <= ALUOut;    
       EXMEM_RegWriteAddr <= RegWriteAddr;
       EXMEM_MemWriteData <= forwardB_result; //SW forwarding
       EXMEM_Zero <= Zero;
       EXMEM_Branch_eq <= IDEX_Branch_eq;
       EXMEM_Branch_ne <= IDEX_Branch_ne;
       EXMEM_MemRead <= IDEX_MemRead;
       EXMEM_MemWrite <= IDEX_MemWrite;
       EXMEM_MemToReg <= IDEX_MemToReg;                  
       EXMEM_RegWrite <= IDEX_RegWrite;
       EXMEM_branch_offset <= branch_offset;
      end
  end
  
  // ALU control
  control_alu control_alu(ALUOp, IDEX_ALUcntrl, IDEX_signExtend[5:0]);
  
   // TO FILL IN: Instantiation of control logic for Forwarding goes here
  bypass forwarding (IDEX_MemWrite,
                    EXMEM_RegWrite, 
                    EXMEM_RegWriteAddr, 
                    MEMWB_RegWrite,
                    MEMWB_RegWriteAddr,
                    IDEX_instr_rt,
                    IDEX_instr_rs,
                    forwardA_sel,
                    forwardB_sel);

  assign forwardA_result = (forwardA_sel == 2'b00) ? IDEX_rdA :
                           (forwardA_sel == 2'b01) ? wRegData :
                           (forwardA_sel == 2'b10) ? EXMEM_ALUOut :
                           32'bx;
  assign forwardB_result = (forwardB_sel == 2'b00) ? IDEX_rdB :
                           (forwardB_sel == 2'b01) ? wRegData :
                           (forwardB_sel == 2'b10) ? EXMEM_ALUOut :
                           32'bx;


/***************** Memory Unit (MEM)  ****************/  

// Data memory 1KB
// Instantiate the Data Memory here 
Memory cpu_DMem (clock, reset, EXMEM_MemRead, EXMEM_MemWrite, EXMEM_ALUOut, EXMEM_MemWriteData, DMemOut);

//Decide branch jump here
  and (br1, EXMEM_Branch_eq, EXMEM_Zero);
  not (br2, EXMEM_Zero);
  and (br3, br2, EXMEM_Branch_ne);
  or (PCSrc, br1, br3);


// MEMWB pipeline register
 always @(posedge clock or negedge reset)
  begin 
    if (reset == 1'b0)     
      begin
       MEMWB_DMemOut <= 32'b0;    
       MEMWB_ALUOut <= 32'b0;
       MEMWB_RegWriteAddr <= 5'b0;
       MEMWB_MemToReg <= 1'b0;                  
       MEMWB_RegWrite <= 1'b0;
      end 
    else 
      begin
       MEMWB_DMemOut <= DMemOut;
       MEMWB_ALUOut <= EXMEM_ALUOut;
       MEMWB_RegWriteAddr <= EXMEM_RegWriteAddr;
       MEMWB_MemToReg <= EXMEM_MemToReg;                  
       MEMWB_RegWrite <= EXMEM_RegWrite;
      end
  end  
  

/***************** WriteBack Unit (WB)  ****************/  
// TO FILL IN: Write Back logic 

assign wRegData = (MEMWB_MemToReg == 1'b0) ? MEMWB_ALUOut : MEMWB_DMemOut;

endmodule
