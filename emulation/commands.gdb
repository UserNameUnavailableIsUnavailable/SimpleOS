set disassembly-flavor intel
symbol-file ./build/SimpleOS.out
target remote localhost:1234
break SimpleMain
