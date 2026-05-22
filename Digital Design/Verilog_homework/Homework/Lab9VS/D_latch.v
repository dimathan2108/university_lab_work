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

