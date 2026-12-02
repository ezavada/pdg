param(
    [string]$Tag,
    [switch]$Configure,
    [string]$OutputDirectory
)

$ErrorActionPreference = "Stop"
Set-StrictMode -Version Latest
$buildJobs = if ($env:PDG_BUILD_JOBS) { [int]$env:PDG_BUILD_JOBS } else { 6 }

function Get-PDGSha256([string]$Path) {
    $stream = [System.IO.File]::OpenRead((Resolve-Path -LiteralPath $Path).Path)
    $sha256 = [System.Security.Cryptography.SHA256]::Create()
    try {
        return ([System.BitConverter]::ToString($sha256.ComputeHash($stream))).Replace('-', '').ToLowerInvariant()
    }
    finally {
        $sha256.Dispose()
        $stream.Dispose()
    }
}

$pdgRoot = (Resolve-Path (Join-Path $PSScriptRoot "..")).Path
$pdgArch = switch ($env:PROCESSOR_ARCHITECTURE) {
    "ARM64" { "arm64" }
    "AMD64" { "x86_64" }
    default { $env:PROCESSOR_ARCHITECTURE.ToLowerInvariant() }
}
$platformBuildDir = Join-Path $pdgRoot "build\win32\$pdgArch"
$mainBuildDir = Join-Path $platformBuildDir "pdg"
$nodeOutDir = Join-Path $platformBuildDir "node\out"
if ([string]::IsNullOrWhiteSpace($OutputDirectory)) {
    $OutputDirectory = Join-Path $pdgRoot "artifacts\release"
}

Push-Location $pdgRoot
try {
    if ([string]::IsNullOrWhiteSpace($Tag)) {
        $Tag = (& git describe --tags --exact-match HEAD 2>$null)
        if ($LASTEXITCODE -ne 0 -or [string]::IsNullOrWhiteSpace($Tag)) {
            throw "HEAD is not tagged. Pass -Tag vMAJOR.MINOR.PATCH when validating a prospective release locally."
        }
    }

    & cmake "-DPDG_SOURCE_DIR=$pdgRoot" "-DRELEASE_TAG=$Tag" -P "cmake\ValidateReleaseVersion.cmake"
    if ($LASTEXITCODE -ne 0) { throw "Release version validation failed." }

    $version = (Get-Content "VERSION" -Raw).Trim()
    $buildCache = Join-Path $mainBuildDir "CMakeCache.txt"
    if ($Configure -or -not (Test-Path $buildCache)) {
        & powershell -NoProfile -ExecutionPolicy Bypass -File ".\configure.ps1" -SkipInstall -Graphics ON -Sound ON -WebTransport ON
        if ($LASTEXITCODE -ne 0) { throw "Windows configuration failed." }
    }

    $cmakeArguments = @(
        "-S", ".",
        "-B", $mainBuildDir,
        "-DBUILD_TESTING=ON",
        "-DPDG_BUILD_NATIVE_NETWORK=ON",
        "-DCAN_BUILD_INTERFACES=OFF",
        "-DCAN_BUILD_JSC_INTERFACES=OFF",
        "-DPDG_HEADLESS=OFF",
        "-DPDG_SOUND=ON",
        "-DPDG_NODE_OUT_DIR=$nodeOutDir"
    )
    & cmake @cmakeArguments
    if ($LASTEXITCODE -ne 0) { throw "CMake release configuration failed." }

    if (-not (Test-Path ".\make.ps1")) {
        Copy-Item ".\tools\make_ps1" ".\make.ps1"
    }
    & powershell -NoProfile -ExecutionPolicy Bypass -File ".\make.ps1" -Target pdg -Config Release
    if ($LASTEXITCODE -ne 0) { throw "Windows release build failed." }

    & cmake -DPDG_SCRIPT_RUNTIME=node -P "cmake\BuildEmbeddedJavaScript.cmake"
    if ($LASTEXITCODE -ne 0) { throw "Embedded JavaScript generation failed." }

    # Build every configured test executable before running the full CTest suite.
    & cmake --build $mainBuildDir --config Release --parallel $buildJobs
    if ($LASTEXITCODE -ne 0) { throw "Windows native test build failed." }

    & ctest --test-dir $mainBuildDir --build-config Release --output-on-failure
    if ($LASTEXITCODE -ne 0) { throw "Native tests failed." }
    if (-not (Test-Path ".\node_modules\jasmine-node\package.json")) {
        $nodeExe = Join-Path $pdgRoot "tools\node.exe"
        if (-not (Test-Path $nodeExe)) {
            $nodeExe = Join-Path $nodeOutDir "Release\node.exe"
        }
        $npmCli = Join-Path $pdgRoot "deps\node\deps\npm\bin\npm-cli.js"
        if (-not (Test-Path $nodeExe) -or -not (Test-Path $npmCli)) {
            throw "The locally built Node.js and its npm CLI are required to install the JavaScript test runner."
        }
        & $nodeExe $npmCli install --no-save --package-lock=false jasmine-node@1.16.0
        if ($LASTEXITCODE -ne 0) { throw "JavaScript test dependency installation failed." }
    }
    & powershell -NoProfile -ExecutionPolicy Bypass -File ".\make.ps1" -Target pdg-node -Config Release
    if ($LASTEXITCODE -ne 0) { throw "Windows Node module build failed." }
    & ".\test\unit.ps1" --node
    if ($LASTEXITCODE -ne 0) { throw "Headless JavaScript tests failed." }
    & ".\test\unit.ps1"
    if ($LASTEXITCODE -ne 0) { throw "Client JavaScript tests failed." }

    # Build a distinct Debug executable with DEBUG logging and full PDB symbols.
    & cmake --build $mainBuildDir --config Debug --target pdg --parallel $buildJobs
    if ($LASTEXITCODE -ne 0) { throw "Windows debug build failed." }

    $sourceExe = Join-Path $mainBuildDir "src\Release\pdg.exe"
    $sourceDebugExe = Join-Path $mainBuildDir "src\Debug\pdg-debug.exe"
    $sourceDebugPdb = Join-Path $mainBuildDir "src\Debug\pdg-debug.pdb"
    foreach ($requiredFile in @($sourceExe, $sourceDebugExe, $sourceDebugPdb)) {
        if (-not (Test-Path $requiredFile)) {
            throw "Expected release file was not produced: $requiredFile"
        }
    }

    $assetBaseName = "pdg-v$version-windows-$pdgArch"
    $debugAssetBaseName = "pdg-debug-v$version-windows-$pdgArch"
    $stageDirectory = Join-Path $OutputDirectory "stage\$assetBaseName"
    $debugStageDirectory = Join-Path $OutputDirectory "stage\$debugAssetBaseName"
    $assetPath = Join-Path $OutputDirectory "$assetBaseName.zip"
    $debugAssetPath = Join-Path $OutputDirectory "$debugAssetBaseName.zip"
    $checksumPath = "$assetPath.sha256"
    $debugChecksumPath = "$debugAssetPath.sha256"

    if (Test-Path $stageDirectory) { Remove-Item $stageDirectory -Recurse -Force }
    if (Test-Path $debugStageDirectory) { Remove-Item $debugStageDirectory -Recurse -Force }
    New-Item -ItemType Directory -Path $stageDirectory -Force | Out-Null
    New-Item -ItemType Directory -Path $debugStageDirectory -Force | Out-Null
    Copy-Item $sourceExe (Join-Path $stageDirectory "pdg.exe")
    Copy-Item $sourceDebugExe (Join-Path $debugStageDirectory "pdg-debug.exe")
    Copy-Item $sourceDebugPdb (Join-Path $debugStageDirectory "pdg-debug.pdb")
    Copy-Item "LICENSE", "README.md", "VERSION" $stageDirectory
    Copy-Item "LICENSE", "README.md", "VERSION" $debugStageDirectory
    $thirdPartyLicenses = [ordered]@{
        "signalsmith-stretch.txt" = "deps\signalsmith-stretch\LICENSE.txt"
        "signalsmith-linear.txt" = "deps\signalsmith-linear\LICENSE.txt"
        "dr-libs.txt" = "deps\dr-libs\LICENSE"
        "nlohmann-json.txt" = "deps\nlohmann\LICENSE.MIT"
        "webtransport.txt" = "src\sys\webtransport\THIRD_PARTY_NOTICES.txt"
        "chipmunk.txt" = "deps\chipmunk\LICENSE.txt"
        "glfw.txt" = "deps\glfw\LICENSE.md"
        "glm.txt" = "deps\glm\copying.txt"
        "libjpeg-turbo.txt" = "deps\libjpeg-turbo\LICENSE.md"
        "libjpeg-turbo-IJG.txt" = "deps\libjpeg-turbo\README.ijg"
        "libtess2.txt" = "deps\libtess2\LICENSE.txt"
        "minizip.txt" = "deps\minizip\LICENSE"
        "node.txt" = "deps\node\LICENSE"
        "ws.txt" = "src\js\vendor\ws\LICENSE"
        "libpng.txt" = "deps\png\LICENSE"
        "SpriterPlusPlus.txt" = "deps\SpriterPlusPlus\LICENSE"
        "tinyxml2.txt" = "deps\SpriterPlusPlus\tinyxml2\license.txt"
    }
    & node "tools/typescript/build.js"
    if ($LASTEXITCODE -ne 0) { throw "TypeScript build failed." }
    foreach ($packageDirectory in @($stageDirectory, $debugStageDirectory)) {
        & node "tools/typescript/stage.js" native $packageDirectory
        if ($LASTEXITCODE -ne 0) { throw "TypeScript packaging failed." }
        $noticesDirectory = Join-Path $packageDirectory "THIRD_PARTY_LICENSES"
        New-Item -ItemType Directory -Path $noticesDirectory -Force | Out-Null
        foreach ($notice in $thirdPartyLicenses.GetEnumerator()) {
            Copy-Item $notice.Value (Join-Path $noticesDirectory $notice.Key)
        }
    }

    # Smoke-test both staged executables rather than their build-tree copies.
    & (Join-Path $stageDirectory "pdg.exe") ".\test\lib\release_runtime_smoke.js"
    if ($LASTEXITCODE -ne 0) { throw "Packaged release executable smoke test failed." }
    & (Join-Path $debugStageDirectory "pdg-debug.exe") ".\test\lib\release_runtime_smoke.js"
    if ($LASTEXITCODE -ne 0) { throw "Packaged debug executable smoke test failed." }

    New-Item -ItemType Directory -Path $OutputDirectory -Force | Out-Null
    if (Test-Path $assetPath) { Remove-Item $assetPath -Force }
    if (Test-Path $checksumPath) { Remove-Item $checksumPath -Force }
    if (Test-Path $debugAssetPath) { Remove-Item $debugAssetPath -Force }
    if (Test-Path $debugChecksumPath) { Remove-Item $debugChecksumPath -Force }
    Compress-Archive -Path (Join-Path $stageDirectory "*") -DestinationPath $assetPath -CompressionLevel Optimal
    Compress-Archive -Path (Join-Path $debugStageDirectory "*") -DestinationPath $debugAssetPath -CompressionLevel Optimal

    $hash = Get-PDGSha256 $assetPath
    "$hash  $([System.IO.Path]::GetFileName($assetPath))" | Set-Content -Path $checksumPath -Encoding ascii
    $debugHash = Get-PDGSha256 $debugAssetPath
    "$debugHash  $([System.IO.Path]::GetFileName($debugAssetPath))" | Set-Content -Path $debugChecksumPath -Encoding ascii

    Write-Host "Created $assetPath"
    Write-Host "Created $checksumPath"
    Write-Host "Created $debugAssetPath"
    Write-Host "Created $debugChecksumPath"
}
finally {
    Pop-Location
}
