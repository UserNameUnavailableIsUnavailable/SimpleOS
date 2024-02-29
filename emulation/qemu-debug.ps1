Start-Job -ScriptBlock {qemu-system-i386.exe ../build/SimpleOS.img -S -s}
Clear-Host
pwsh -Command {gdb --quiet --symbols ../build/Kernel/SimpleMain.out --command=./commands.gdb}