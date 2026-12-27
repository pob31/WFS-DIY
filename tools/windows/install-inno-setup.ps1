<#
    Inno Setup, at the version and with the hash written here, for the Windows
    installers (release.yml, plugins-ci.yml, plugins-release.yml).

    "choco install innosetup" took whatever version there was that day, and did
    nothing on a runner image that already had one: the compiler that writes the
    installers changed without anyone deciding it. This takes one version from
    its publisher's release page and refuses a file that is not the one it was
    when it was chosen.

    To go to another version, change both lines below. The hash is the one GitHub
    shows next to the file:
      https://github.com/jrsoftware/issrc/releases

    Writes the full path of ISCC.exe, and nothing else, to the output.
#>
param([string] $Destination = (Join-Path ([IO.Path]::GetTempPath()) 'inno-setup'))

$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue'   # Invoke-WebRequest is slow with it

$version = '6.7.4'
$sha256  = 'a549929319f9120716677c685535ca4671e4b937b5fdc87e2585f32d8eb30e8c'

$tag   = 'is-' + $version.Replace('.', '_')
$setup = Join-Path ([IO.Path]::GetTempPath()) "innosetup-$version.exe"
Invoke-WebRequest "https://github.com/jrsoftware/issrc/releases/download/$tag/innosetup-$version.exe" -OutFile $setup

$got = (Get-FileHash $setup -Algorithm SHA256).Hash
if ($got -ne $sha256) { throw "innosetup-$version.exe is not the file it was: SHA-256 $got, expected $sha256" }

# Portable: into its own folder, whatever else is installed on this computer
$install = Start-Process $setup -Wait -PassThru -ArgumentList '/VERYSILENT', '/SUPPRESSMSGBOXES', '/NORESTART',
                                                             '/CURRENTUSER', '/PORTABLE=1', "/DIR=`"$Destination`""
if ($install.ExitCode -ne 0) { throw "The Inno Setup installer failed ($($install.ExitCode))" }

$iscc = Join-Path $Destination 'ISCC.exe'
if (-not (Test-Path $iscc)) { throw "ISCC.exe not found at $iscc" }
$iscc
