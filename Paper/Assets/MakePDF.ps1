$visioDrawings = Get-ChildItem -Recurse -Filter "*.vsdx"
Write-Host "Converting Visio documents to PDF."
 
try
{
    $visio = New-Object -ComObject Visio.Application
    $visio.Visible = $False
 
    foreach ($drawing in $visioDrawings)
    {
        
        $pdfname = [IO.Path]::ChangeExtension($drawing.FullName, '.pdf')
        Write-Host "Converting:" $drawing.FullName "to" $pdfname
        $document = $visio.Documents.Open($drawing.FullName)
        # http://msdn.microsoft.com/en-us/library/office/ff766893.aspx
        $document.ExportAsFixedFormat(1, $pdfname, 1, 0)
    }
}
catch
{
    Write-Error $_
}
finally
{
    if ($visio) 
    {
        $visio.Quit()
    }
}

$dotDrawings = Get-ChildItem  -Recurse -Filter "*.dot"
Write-Host "Converting dot source to PDF."
try
{
    foreach ($dot in $dotDrawings)
    {
        $pdfname = $dot.FullName -replace("\.dot$", ".pdf")
        Write-Host "Converting" $dot.FullName "to" $pdfname
        dot $dot.FullName -Tpdf > $pdfname
    }
}
catch
{
    Write-Error $_
}