[CmdletBinding()]
param()

$projectRoot = Split-Path -Parent $MyInvocation.MyCommand.Path
$outputDirectory = Join-Path $projectRoot "outputs"
New-Item -ItemType Directory -Force -Path $outputDirectory | Out-Null

$outputPath = Join-Path $outputDirectory "traceroute_output.txt"
Write-Host "Running: tracert -d 8.8.8.8"
& tracert.exe -d 8.8.8.8 2>&1 | Tee-Object -FilePath $outputPath
$exitCode = $LASTEXITCODE

Write-Host "Saved actual output to: $outputPath"
if ($exitCode -ne 0) {
    Write-Warning (
        "tracert exited with code $exitCode. Timeouts are valid observations " +
        "and may reflect ICMP filtering."
    )
}
