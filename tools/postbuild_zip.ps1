# Post-build: packs the mod into <OutDir>\LoneEcho2_bhaptics.zip, laid out to unpack into the game folder
# (ready-at-dawn-lone-echo-2):
#   bin\win10\winmm.dll
#   bin\win10\LoneEcho2_bhaptics\LoneEcho2_bhaptics.ini, bhaptics_library.dll, licenses
# With -GameDir it also copies the same files there for testing (the replaced ini is kept as .bak).
param(
    [Parameter(Mandatory)] [string]$Dll,
    [Parameter(Mandatory)] [string]$ProjectDir,
    [Parameter(Mandatory)] [string]$OutDir,
    [string]$GameDir = ""
)
$ErrorActionPreference = "Stop"

$stage = Join-Path $OutDir "package"
if (Test-Path $stage) { Remove-Item $stage -Recurse -Force }
$bin = Join-Path $stage "bin\win10"
$sub = Join-Path $bin "LoneEcho2_bhaptics"
New-Item -ItemType Directory -Path $sub -Force | Out-Null
Copy-Item $Dll (Join-Path $bin "winmm.dll")
Copy-Item (Join-Path $ProjectDir "config\LoneEcho2_bhaptics.ini") $sub
Copy-Item (Join-Path $ProjectDir "libs\bhaptics\bhaptics_library.dll") $sub
Copy-Item (Join-Path $ProjectDir "libs\minhook\LICENSE.txt") (Join-Path $sub "LICENSE-minhook.txt")
Copy-Item (Join-Path $ProjectDir "libs\LICENSE-le2-mod-engine.txt") $sub

$zip = Join-Path $OutDir "LoneEcho2_bhaptics.zip"
if (Test-Path $zip) { Remove-Item $zip -Force }
Compress-Archive -Path (Join-Path $stage "*") -DestinationPath $zip
Write-Host "postbuild_zip: $zip"

if ($GameDir -and (Test-Path (Join-Path $GameDir "bin\win10\loneecho2.exe"))) {
    try {
        $ini = Join-Path $GameDir "bin\win10\LoneEcho2_bhaptics\LoneEcho2_bhaptics.ini"
        if (Test-Path $ini) { Copy-Item $ini "$ini.bak" -Force }
        Copy-Item (Join-Path $stage "*") $GameDir -Recurse -Force
        Write-Host "postbuild_zip: copied to $GameDir"
    } catch {
        Write-Host "postbuild_zip: warning: copy failed (is the game running?): $($_.Exception.Message)"
    }
}
exit 0
