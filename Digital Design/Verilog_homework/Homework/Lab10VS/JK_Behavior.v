module JK_Behavior_a (QA,J,K,CLK,reset);
    output reg QA;
    input J,K,CLK,reset;

    always @ (posedge CLK, negedge reset) begin
        if (reset == 0) begin
            QA <= 0;
        end
        else begin 
            QA <= ((J & (~QA)) | ((~K) & QA));
            if (QA == 0) begin
                QA <= J;
            end
            else begin
                QA <= ~K;
            end
        end
    end
endmodule

module JK_Behavior_b (QB,J,K,CLK,reset);
    output reg QB;
    input J,K,CLK,reset;

    always @ (posedge CLK, negedge reset) begin
        if (reset == 0) begin
            QB <= 0;
        end
        else begin
            case ({J,K})
            2'b00: QB <= QB;
            2'b01: QB <= 0;
            2'b10: QB <= 1;
            2'b11: QB <= ~QB;
            endcase
        end
    end
endmodule

module t_JK_Behavior;
    wire QA,QB;
    reg J,K,reset,CLK;

    JK_Behavior_a dut1 (QA,J,K,CLK,reset);
    JK_Behavior_b dut2 (QB,J,K,CLK,reset);

    always #5 CLK <= ~CLK;
    initial begin
        $dumpfile("lab10.vcd");
        $dumpvars(0, t_JK_Behavior);
        #0 CLK <= 1'b0;
           J <= 1'b0;
           K <= 1'b0;
        #2 reset <= 1'b1;
        #1 reset <= 1'b0;
        #1 reset <= 1'b1;
        #6 J <= 1'b1;
           K <= 1'b0;
        #10 J <= 1'b1;
            K <= 1'b1;
        #20 J <= 1'b0;
            K <= 1'b1;
        #10 J <= 1'b1;
            K <= 1'b1;
        #20 $finish;
    end

    initial $monitor ("Time = %3d, reset = %b, clock = %b, J = %b, K = %b, QA = %b, QB = %b", $time, reset, CLK, J, K, QA, QB);
endmodule