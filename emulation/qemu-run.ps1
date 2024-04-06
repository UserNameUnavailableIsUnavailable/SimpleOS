Push-Location
Set-Location $PSScriptRoot/../
qemu-system-i386 ./build/SimpleOS.img -m 32
Pop-Location