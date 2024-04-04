Push-Location
Set-Location $PSScriptRoot/../
qemu-system-i386 ./build/SimpleOS.img
Pop-Location