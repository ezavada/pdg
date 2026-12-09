# Launch with the Windows PDG runtime; use PDG_RUNTIME to select another build.
$ErrorActionPreference = 'Stop'
$poseRepoRoot = (Resolve-Path (Join-Path $PSScriptRoot '../..')).Path
$poseRuntime = if ($env:PDG_RUNTIME) { $env:PDG_RUNTIME } else { Join-Path $poseRepoRoot 'pdg.exe' }
if (-not (Test-Path $poseRuntime -PathType Leaf)) {
    throw "PDG runtime not found: $poseRuntime. Build PDG or set PDG_RUNTIME."
}
& $poseRuntime (Join-Path $PSScriptRoot 'viewer.js') --default-dir (Join-Path $poseRepoRoot 'build/pose-converter/v5') @args
exit $LASTEXITCODE
