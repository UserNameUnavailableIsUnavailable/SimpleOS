#!/usr/bin/pwsh
Push-Location
Set-Location $PSScriptRoot/..
New-Item -Type Directory -Path ./build/log -Force
bochsdbg -f "./emulation/bochs-debug.cfg" -dbglog "build/log/SimpleOS-debug.log"
Pop-Location