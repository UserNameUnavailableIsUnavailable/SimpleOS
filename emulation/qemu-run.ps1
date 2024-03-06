Push-Location
Set-Location $PSScriptRoot/../
qemu-system-i386 -ArgumentList "./build/SimpleOS.img"
Pop-Location