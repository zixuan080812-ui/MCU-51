param([string]$LogPath)
$ErrorActionPreference = "Stop"
$lines = @(Get-Content -LiteralPath $LogPath)
$groups = [ordered]@{}
$body = New-Object System.Collections.Generic.List[string]
$i = 0
while ($i -lt $lines.Count) {
    $line = $lines[$i]
    if ($line -match "^[*][*][*] WARNING L([0-9]+): *(.*?) *$") {
        $code = $Matches[1]
        $msg = $Matches[2]
        $key = "L$code|$msg"
        $segs = New-Object System.Collections.Generic.List[string]
        while ($i + 1 -lt $lines.Count -and $lines[$i + 1] -match "^ +(SEGMENT|SYMBOL|MODULE): *([^ ]+)") {
            $i++
            $segs.Add($Matches[2])
        }
        if (-not $groups.Contains($key)) {
            $groups[$key] = @{ code = "L$code"; msg = $msg; items = (New-Object System.Collections.Generic.List[string]) }
        }
        foreach ($s in $segs) { $groups[$key].items.Add($s) }
    }
    elseif ($line.Trim() -ne "") { $body.Add($line) }
    $i++
}
foreach ($l in $body) { Write-Output $l }
if ($groups.Count -gt 0) {
    Write-Output ""
    Write-Output "--- warnings grouped ---"
    foreach ($k in $groups.Keys) {
        $g = $groups[$k]
        Write-Output ("WARNING {0} (x{1}): {2}" -f $g.code, $g.items.Count, $g.msg)
        foreach ($it in $g.items) { Write-Output ("    " + $it) }
    }
}
