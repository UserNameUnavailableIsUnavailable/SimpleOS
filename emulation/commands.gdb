source C:\toolchain\MSYS2\ucrt64\lib\python3.11\site-packages\voltron\entry.py
set disassembly-flavor intel
target remote localhost:1234
symbol-file ../build/SimpleOS.out
break SimpleMain
