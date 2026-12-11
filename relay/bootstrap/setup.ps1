# Loso Relay - one-time setup (DRAFT). Run in a normal (NOT admin) PowerShell window.
# Works in Windows PowerShell 5.1 or PowerShell 7. Builds the JUCE agent with CMake + VS 2022 C++.
# DO NOT RUN until ChatGPT and Muse have reviewed the relay PR and Loso Jones has approved it.
[CmdletBinding()]
param(
    [string]$Sandbox  = "C:\Users\nakaj\Documents\Loso Studio\sandbox",
    [string]$RelayDir = "C:\Users\nakaj\LosoRelay",
    [string]$RepoUrl  = "https://github.com/LosoMedia/LosoMedia-ai-command-center.git",
    [switch]$AllowNetworkJobs
)
$ErrorActionPreference = "Stop"

function Find-Exe([string]$name, [string[]]$fallbacks) {
    $cmd = Get-Command $name -CommandType Application -ErrorAction SilentlyContinue | Select-Object -First 1
    if ($cmd -and $cmd.Source -like "*.exe") { return $cmd.Source }
    foreach ($f in $fallbacks) { if (Test-Path -LiteralPath $f) { return $f } }
    return $null
}

$principal = New-Object Security.Principal.WindowsPrincipal([Security.Principal.WindowsIdentity]::GetCurrent())
if ($principal.IsInRole([Security.Principal.WindowsBuiltInRole]::Administrator)) {
    throw "Please run this from a normal (non-admin) PowerShell window."
}

$git   = Find-Exe "git"   @("C:\Program Files\Git\cmd\git.exe")
$cmake = Find-Exe "cmake" @("C:\Program Files\CMake\bin\cmake.exe",
                            "C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe")
if (-not $git)   { throw "git.exe not found. Install Git for Windows first." }
if (-not $cmake) { throw "cmake.exe not found. Install CMake (or the VS 2022 'C++ CMake tools' component)." }
$ctest = Join-Path (Split-Path $cmake) "ctest.exe"
$cargo = Find-Exe "cargo" @("$env:USERPROFILE\.cargo\bin\cargo.exe")
$node  = Find-Exe "node"  @("C:\Program Files\nodejs\node.exe")
$npmCli = if ($node) { Join-Path (Split-Path $node) "node_modules\npm\bin\npm-cli.js" } else { $null }

$clone    = Join-Path $RelayDir "command-center"
$stateDir = Join-Path $env:LOCALAPPDATA "LosoRelay"
New-Item -ItemType Directory -Force -Path $Sandbox, $RelayDir, $stateDir, (Join-Path $stateDir "bin") | Out-Null

# 1) Dedicated clone used ONLY by the relay (not your working copy).
if (-not (Test-Path (Join-Path $clone ".git"))) { & $git clone --quiet $RepoUrl $clone }
& $git -C $clone checkout --quiet main
& $git -C $clone pull --ff-only --quiet origin main
& $git -C $clone config user.name  "Loso Relay (Loso Jones's PC)"
& $git -C $clone config user.email "loso-relay@localhost.invalid"

# 2) Build the JUCE agent (first build fetches JUCE 8.0.4 via CMake FetchContent; needs internet once).
$src = Join-Path $clone "relay\agent"
$bld = Join-Path $RelayDir "agent-build"
& $cmake -S $src -B $bld -G "Visual Studio 17 2022" -A x64 -DLOSO_RELAY_TESTS=ON
& $cmake --build $bld --config Release --parallel
& (Join-Path $bld "LosoRelayTests_artefacts\Release\LosoRelayTests.exe") (Join-Path $src "allowlist.json")
if ($LASTEXITCODE -ne 0) { throw "Relay unit tests failed - do not use the agent." }
Copy-Item (Join-Path $bld "LosoRelay_artefacts\Release\LosoRelay.exe") (Join-Path $stateDir "bin\LosoRelay.exe") -Force

# 3) Pin the allowlist LOCALLY (the agent never reads the repo copy directly).
Copy-Item (Join-Path $src "allowlist.json") (Join-Path $stateDir "allowlist.json") -Force

# 4) Local config (outside the repo and the sandbox).
$programs = [ordered]@{ git = $git; cmake = $cmake; ctest = $ctest }
if ($cargo)  { $programs.cargo  = $cargo }
if ($node)   { $programs.node   = $node }
if ($npmCli -and (Test-Path $npmCli)) { $programs.npmCli = $npmCli }
$config = [ordered]@{
    sandbox = $Sandbox; clone = $clone; stateDir = $stateDir
    allowlist = (Join-Path $stateDir "allowlist.json"); approver = "Loso Jones"; branch = "main"
    pollSeconds = 60; stepTimeoutSeconds = 900; outputCapBytes = 262144
    allowNetworkJobs = [bool]$AllowNetworkJobs; push = $true; programs = $programs
}
$config | ConvertTo-Json -Depth 4 | Set-Content -Encoding UTF8 (Join-Path $stateDir "relay-config.json")

Write-Host ""
Write-Host "Loso Relay is set up (nothing is running yet)."
Write-Host "  Agent:   $stateDir\bin\LosoRelay.exe"
Write-Host "  Config:  $stateDir\relay-config.json"
Write-Host "  Sandbox: $Sandbox"
Write-Host ""
Write-Host "Start watching (leave the window open):"
Write-Host "  & `"$stateDir\bin\LosoRelay.exe`" --config `"$stateDir\relay-config.json`" --watch"
Write-Host "Approve a batch (in another window):"
Write-Host "  & `"$stateDir\bin\LosoRelay.exe`" --config `"$stateDir\relay-config.json`" --approve <job-id>"
Write-Host "Stop everything: Ctrl+C, or:  New-Item `"$stateDir\STOP`""
