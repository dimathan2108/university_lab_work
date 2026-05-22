iverilog -Wall -Winfloop -o testbench.out testbench.v
vvp testbench.out
gtkwave library.vcd