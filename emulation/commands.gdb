set disassembly-flavor intel
symbol-file ./build/SimpleOS.dbg
target remote localhost:1234
break SimpleMain
