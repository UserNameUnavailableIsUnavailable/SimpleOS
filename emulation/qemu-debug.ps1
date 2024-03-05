[cmdletbinding()]
param(
    [parameter(Mandatory=$True)]
    [validateset('gdb', 'lldb')]
    [string] $option
)

enum DEBUGGER_ENUM {gdb; lldb}
[DEBUGGER_ENUM] $debugger = $option
Start-Job -ScriptBlock {qemu-system-i386 ../build/SimpleOS.img -S -s}
Clear-Host
if ($debugger -eq [DEBUGGER_ENUM]::gdb)
{
    gdb --command=./commands.gdb
}
elseif ($debugger -eq [DEBUGGER_ENUM]::lldb)
{
    lldb --source ./commands.lldb 
}
