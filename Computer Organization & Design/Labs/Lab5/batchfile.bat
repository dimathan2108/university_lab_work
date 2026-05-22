iverilog -Wall -Winfloop -o lab5_testbench.out lab5_testbench.v
vvp lab5_testbench.out
gtkwave cpu_tb.vcd config.gtkw