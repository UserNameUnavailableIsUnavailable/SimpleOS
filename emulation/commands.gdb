set disassembly-flavor intel
target remote localhost:1234
symbol-file ../build/SimpleOS.out
break SimpleMain