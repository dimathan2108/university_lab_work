iverilog -Wall -Winfloop -o testbench.out testbench.v
vvp testbench.out
gtkwave tb_dumpfile.vcd config.gtkw