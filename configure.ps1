if (-not (Test-Path "$PSScriptRoot/template"))
{
    New-Item -Type Directory -Path $PSScriptRoot/template
}
if (-not (Test-Path "$PSScriptRoot/template/hd_1GiB.img"))
{
    Write-Host "qemu-img create -q -u `"$PSScriptRoot/template/hd_1GiB.img`" 1G"
    qemu-img create -q -u "$PSScriptRoot/template/hd_1GiB.img" 1G
}