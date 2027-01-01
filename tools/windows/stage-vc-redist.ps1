<#
    Copies the Visual C++ runtime installer that goes with the compiler on this
    computer to Installer\redist\, where both installer scripts take it from
    (Installer\vc-runtime.iss).

    The app, its GPU and head-tracking plugins and the DAW plugins all use the
    runtime as DLLs, which Windows does not bring. vc_redist.x64.exe is part of
    Visual Studio, so nothing is downloaded.

    Run it once before compiling an installer by hand; the release workflows do.
#>
$ErrorActionPreference = 'Stop'

$vswhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
if (-not (Test-Path $vswhere)) { throw 'vswhere.exe was not found: is Visual Studio installed?' }

# The newest there is: a runtime runs what an older compiler made, not the other way round
$found = & $vswhere -products * -prerelease -find 'VC\Redist\MSVC\*\vc_redist.x64.exe' |
    ForEach-Object { Get-Item $_ } |
    Sort-Object { [version] $_.VersionInfo.FileVersionRaw } |
    Select-Object -Last 1
if (-not $found) { throw 'vc_redist.x64.exe was not found in any Visual Studio on this computer (component "C++ redistributable update")' }

$folder = Join-Path $PSScriptRoot '..\..\Installer\redist'
New-Item -ItemType Directory -Force $folder | Out-Null
Copy-Item $found.FullName (Join-Path $folder 'vc_redist.x64.exe') -Force
Write-Host "Visual C++ runtime $($found.VersionInfo.FileVersionRaw) from $($found.FullName)"
