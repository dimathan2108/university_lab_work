module D_latch (Q, D, enable);
    output Q;
    input D, enable;
    reg Q;

    always @ (D or enable) begin
        if (enable == 0)
        Q = Q;
        else if (enable == 1)
        Q = D;
    end
endmodule


module t_D_latch;
    wire Q;
    reg D,enable;


    D_latch dut (Q, D, enable);

    initial begin
      $dumpfile("lab09.vcd");
      $dumpvars(0, t_D_latch);

      #2 enable = 1'b0;
      #8 D = 1'b0;
      #10 D = 1'b1;
      #10 enable = 1'b1;
      #10 D = 1'b0;
      #10 D = 1'b1;
      #10 enable = 1'b0;
      #10 D = 1'b0;
      #10 D = 1'b1;
      #10 $finish;
    end

    initial $monitor("Enable = %b, D = %b, Q = %b", enable, D, Q);
endmodule