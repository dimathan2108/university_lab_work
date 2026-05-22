iverilog -Wall -Winfloop -o testbench.out testbench1.v
vvp testbench.out
gtkwave tb_dumpfile.vcd config.gtkw