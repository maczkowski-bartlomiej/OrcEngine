<#
.SYNOPSIS
    Runs TestProject demo from its build directory and inspects logs.
.DESCRIPTION
    Ensures TestProject is executed with its working directory set to build/<preset>,
    guaranteeing that relative shader and asset paths resolve properly as required by AGENTS.md.
    Inspects logs/TestProject.log for errors and crashes.
.EXAMPLE
    .\scripts\run-demo.ps1
    .\scripts\run-demo.ps1 -Preset windows-release
    .\scripts\run-demo.ps1 -TimeoutSeconds 10 -FailOnErrorLog
#>

[CmdletBinding()]
param(
    [string]$Preset = "windows-debug",
    [int]$TimeoutSeconds = 0,
    [switch]$FailOnErrorLog,
    [string[]]$ExpectLogPattern = @()
)

$ErrorActionPreference = "Stop"

$repoRoot = Resolve-Path "$PSScriptRoot\.."
$buildDir = Join-Path $repoRoot "build\$Preset"
$isWindows = [System.Environment]::OSVersion.Platform -match "Win"
$exeName = if ($isWindows) { "TestProject.exe" } else { "TestProject" }
$exePath = Join-Path $buildDir $exeName

Write-Host "`n=== OrcEngine Demo Runner ===" -ForegroundColor Cyan
Write-Host "Working Directory: $buildDir" -ForegroundColor DarkGray

if (-not (Test-Path $exePath)) {
    Write-Host "Executable '$exeName' not found in $buildDir." -ForegroundColor Red
    Write-Host "Please build first using: .\scripts\build.ps1 -Preset $Preset" -ForegroundColor Yellow
    exit 1
}

$logPath = Join-Path $buildDir "logs\TestProject.log"

# Clean stale log file before launch (Logger::init creates/truncates on start)
if (Test-Path $logPath) {
    Remove-Item -Path $logPath -Force -ErrorAction SilentlyContinue
}

Write-Host "Launching $exeName..." -ForegroundColor Green
$procInfo = New-Object System.Diagnostics.ProcessStartInfo
$procInfo.FileName = $exePath
$procInfo.WorkingDirectory = $buildDir
$procInfo.UseShellExecute = $false

if ($TimeoutSeconds -gt 0) {
    $smokeSec = [Math]::Max(1, $TimeoutSeconds - 2)
    $procInfo.EnvironmentVariables["ORC_SMOKE_TEST_SECONDS"] = "$smokeSec"
    Write-Host "Running with $TimeoutSeconds second(s) timeout (ORC_SMOKE_TEST_SECONDS=$smokeSec)..." -ForegroundColor DarkGray
}

$proc = [System.Diagnostics.Process]::Start($procInfo)

$timedOut = $false
if ($TimeoutSeconds -gt 0) {
    $finished = $proc.WaitForExit($TimeoutSeconds * 1000)
    if (-not $finished) {
        Write-Host "Timeout reached ($TimeoutSeconds s). Process did not exit gracefully via Window::close()." -ForegroundColor Red
        $proc.Kill()
        $proc.WaitForExit()
        $timedOut = $true
    }
} else {
    $proc.WaitForExit()
}

$exitCode = $proc.ExitCode
Write-Host "Process exited with code: $exitCode" -ForegroundColor White

# Log analysis
$hasLogErrors = $false
$appendedLogText = ""
if (Test-Path $logPath) {
    Write-Host "`n=== TestProject Log Output ===" -ForegroundColor Cyan
    $appendedLogText = [System.IO.File]::ReadAllText($logPath)

    $lines = $appendedLogText -split "`r?`n"
    $tail = $lines | Select-Object -Last 20
    foreach ($line in $tail) {
        if ($line -match "\[(error|critical)\]|fatal|crash|assert") {
            Write-Host "  $line" -ForegroundColor Red
            $hasLogErrors = $true
        } else {
            Write-Host "  $line" -ForegroundColor Gray
        }
    }

    if ($appendedLogText -match "\[(error|critical)\]|fatal|crash|assert") {
        $hasLogErrors = $true
    }
}

if ($timedOut) {
    Write-Host "`nDemo timed out without shutting down cleanly!" -ForegroundColor Red
    exit 1
}

if ($exitCode -ne 0) {
    Write-Host "`nDemo crashed or exited with non-zero exit code: $exitCode" -ForegroundColor Red
    exit $exitCode
}

if ($FailOnErrorLog -and $hasLogErrors) {
    Write-Host "`nErrors found in TestProject.log!" -ForegroundColor Red
    exit 1
}

$missingPatterns = $false
foreach ($pattern in $ExpectLogPattern) {
    if (-not $appendedLogText.Contains($pattern)) {
        Write-Host "Missing expected log pattern: '$pattern'" -ForegroundColor Red
        $missingPatterns = $true
    } else {
        Write-Host "Found expected log pattern: '$pattern'" -ForegroundColor Green
    }
}

if ($missingPatterns) {
    Write-Host "`nRequired log patterns missing from TestProject.log!" -ForegroundColor Red
    exit 1
}

Write-Host "`nDemo run completed successfully." -ForegroundColor Green
exit 0
