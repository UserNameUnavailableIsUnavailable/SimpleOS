if ($args.Count -eq 0)
{
    mingw32-make --file=Makefile.mk --directory=$PSScriptRoot
}
foreach ($mod in $args)
{
    mingw32-make --file=Makefile.mk --directory=$PSScriptRoot $mod
    if (-not $?)
    {
        return $False
    }
}