[CmdletBinding()]
param()

$projectRoot = Split-Path -Parent $MyInvocation.MyCommand.Path
$outputDirectory = Join-Path $projectRoot "outputs"
New-Item -ItemType Directory -Force -Path $outputDirectory | Out-Null

function Invoke-CommandAndSave {
    param(
        [Parameter(Mandatory = $true)]
        [string]$Program,

        [Parameter(Mandatory = $true)]
        [string[]]$Arguments,

        [Parameter(Mandatory = $true)]
        [string]$OutputName
    )

    $outputPath = Join-Path $outputDirectory $OutputName
    Write-Host "Running: $Program $($Arguments -join ' ')"

    # Windows PowerShell 5.1 converts native stderr into verbose ErrorRecord
    # text when 2>&1 is piped directly. cmd.exe combines the native streams.
    $commandLine = "$Program $($Arguments -join ' ') 2>&1"
    & cmd.exe /d /c $commandLine | Tee-Object -FilePath $outputPath
    $exitCode = $LASTEXITCODE

    Write-Host "Saved actual output to: $outputPath"
    if ($exitCode -ne 0) {
        Write-Warning (
            "$Program exited with code $exitCode. " +
            "The saved output is retained for the report."
        )
    }
}

# Direct DNS lookups. nslookup usually bypasses the Windows DNS cache.
Invoke-CommandAndSave -Program "nslookup.exe" -Arguments @("www.ietf.org") `
    -OutputName "dns_ietf_output.txt"
Invoke-CommandAndSave -Program "nslookup.exe" -Arguments @("www.vit.ac.in") `
    -OutputName "dns_vit_output.txt"

# Run while Wireshark captures traffic and compare whether a DNS query is
# visible for the first and second ping.
Invoke-CommandAndSave -Program "ping.exe" -Arguments @("-n", "1", "www.ietf.org") `
    -OutputName "dns_cache_ping_first.txt"
Invoke-CommandAndSave -Program "ping.exe" -Arguments @("-n", "1", "www.ietf.org") `
    -OutputName "dns_cache_ping_second.txt"
