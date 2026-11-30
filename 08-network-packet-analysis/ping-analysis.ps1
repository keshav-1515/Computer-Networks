[CmdletBinding()]
param()

$projectRoot = Split-Path -Parent $MyInvocation.MyCommand.Path
$outputDirectory = Join-Path $projectRoot "outputs"
New-Item -ItemType Directory -Force -Path $outputDirectory | Out-Null

function Invoke-PingAndSave {
    param(
        [Parameter(Mandatory = $true)]
        [string[]]$PingArguments,

        [Parameter(Mandatory = $true)]
        [string]$OutputName
    )

    $outputPath = Join-Path $outputDirectory $OutputName
    Write-Host "Running: ping $($PingArguments -join ' ')"
    & ping.exe @PingArguments 2>&1 | Tee-Object -FilePath $outputPath
    $exitCode = $LASTEXITCODE

    Write-Host "Saved actual output to: $outputPath"
    if ($exitCode -ne 0) {
        Write-Warning (
            "ping exited with code $exitCode. Timeouts may be caused by " +
            "network ICMP filtering."
        )
    }
}

# First packet-capture command.
Invoke-PingAndSave -PingArguments @("-n", "2", "example.com") `
    -OutputName "first_ping_output.txt"

# ICMP Echo Request/Reply experiment.
Invoke-PingAndSave -PingArguments @("-n", "4", "8.8.8.8") `
    -OutputName "icmp_ping_output.txt"
