`include"D_FF.v"

module JK_FF (Q,J,K,CLK,reset);
    inout Q;
    input J,K,CLK,reset;
    wire w1,w2,w3,w4;

    and (w1, J, ~Q);
    not (w2, K);
    and (w3, w2, Q);
    or (w4, w1, w3);
    D_FF D1(Q, w4, CLK, reset);

    //always @ (posedge CLK, posedge reset) begin
    //    if (reset == 1) begin
    //        Q <= 0;
    //    end
    //    else begin
    //        if (J != K) begin
    //        Q <= J;
    //        end
    //        else if (J == 1 && K == 1) begin
    //        Q <= ~Q;
    //        end
    //    end
    //end
endmodule