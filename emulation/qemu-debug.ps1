Start-Job -ScriptBlock {qemu-system-i386 ../build/SimpleOS.img -S -s}
Clear-Host
pwsh -Command {gdb --quiet --symbols ../build/SimpleOS.out --command=./commands.gdb}
