#!/usr/bin/pwsh
Push-Location
Set-Location $PSScriptRoot/../
qemu-system-i386 -drive file=./build/SimpleOS.img,format=raw,media=disk,index=0 
Pop-Location
