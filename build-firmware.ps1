param(
    [ValidatePattern('^[A-Za-z0-9_-]+$')]
    [string]$Application = 'contiki-check'
)

$nxpShellPath = 'C:\NXP\bstudio_nxp\msys\bin\bash.exe'
$compilerPath = 'C:\NXP\bstudio_nxp\sdk\Tools\ba-elf-ba2-r36379\bin'
$sdkPath = 'C:\NXP\bstudio_nxp\sdk\JN-SW-4163'
$contikiHeaderPath = Join-Path $PSScriptRoot '..\..\contiki-ng\os\contiki.h'
$applicationPath = Join-Path $PSScriptRoot ($Application + '.c')

foreach ($requiredPath in @($nxpShellPath, $compilerPath, $sdkPath, $contikiHeaderPath, $applicationPath)) {
    if (-not (Test-Path -LiteralPath $requiredPath)) {
        throw "Required file or directory is missing: $requiredPath"
    }
}

# The validated application name is the only variable passed to the shell.
$buildCommand = 'export PATH=/c/NXP/bstudio_nxp/msys/bin:/c/NXP/bstudio_nxp/sdk/Tools/ba-elf-ba2-r36379/bin:$PATH; make TARGET=jn516x CHIP=JN5168 JN516x_WITH_DONGLE=1 ' + $Application + '.jn516x.bin'

Push-Location -LiteralPath $PSScriptRoot
try {
    & $nxpShellPath --noprofile --norc -c $buildCommand
    $buildInvocationSucceeded = $?
    if (-not $buildInvocationSucceeded) {
        throw 'The NXP build command did not complete successfully. See the error above.'
    }
    if ($LASTEXITCODE -ne 0) {
        throw "Firmware build failed with exit code $LASTEXITCODE."
    }
} finally {
    Pop-Location
}

$firmwarePath = Join-Path $PSScriptRoot ($Application + '.jn516x.bin')
if (-not (Test-Path -LiteralPath $firmwarePath)) {
    throw "The build did not produce the expected firmware: $firmwarePath"
}

Write-Output "Firmware ready: $firmwarePath"
Write-Output 'Program this binary using BeyondStudio.'
