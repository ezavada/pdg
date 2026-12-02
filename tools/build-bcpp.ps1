function Build-BcppIfNeeded {
    param(
        [string]$RepoRoot,
        [string]$VsGenerator
    )
    $cachedExe = Join-Path $RepoRoot "$pdgBuildRoot\bcpp\Release\bcpp.exe"
    if (Test-Path $cachedExe) { return $true }
    if (Get-Command bcpp -ErrorAction SilentlyContinue) { return $true }
    if ([string]::IsNullOrEmpty($CMAKE_PATH)) {
        Write-Warning-Status "CMake path not set; skipping bcpp build."
        return $false
    }
    $zip = Join-Path $RepoRoot "tools\bcpp.tar.zip"
    if (-not (Test-Path $zip)) {
        Write-Warning-Status "tools/bcpp.tar.zip not found; skipping bcpp build."
        return $false
    }
    $extractRoot = Join-Path $RepoRoot "$pdgBuildRoot\bcpp-src"
    $innerTar = Join-Path $extractRoot "bcpp.tar"
    $srcDir = Join-Path $extractRoot "bcpp-20120318\code"
    if (-not (Test-Path $srcDir)) {
        Write-Status "Extracting bcpp source from tools/bcpp.tar.zip..." "Cyan"
        if (-not (Test-Path $extractRoot)) {
            New-Item -ItemType Directory -Force -Path $extractRoot | Out-Null
        }
        Expand-Archive -LiteralPath $zip -DestinationPath $extractRoot -Force
        if (-not (Test-Path $innerTar)) {
            Write-Warning-Status "bcpp.tar missing inside tools/bcpp.tar.zip"
            return $false
        }
        & tar -xf $innerTar -C $extractRoot | Out-Host
        if ($LASTEXITCODE -ne 0) {
            Write-Warning-Status "tar extract of bcpp.tar failed with exit $LASTEXITCODE"
            return $false
        }
    }
    $cmakeLists = Join-Path $RepoRoot "tools\bcpp\CMakeLists.txt"
    if (-not (Test-Path $cmakeLists)) {
        Write-Warning-Status "tools/bcpp/CMakeLists.txt not found; skipping bcpp build."
        return $false
    }
    $bcppBuildDir = Join-Path $RepoRoot "$pdgBuildRoot\bcpp"
    $bcppExe = Join-Path $bcppBuildDir "Release\bcpp.exe"
    if (Test-Path $bcppExe) {
        Write-Status "bcpp already present: $bcppExe" "Gray"
        return $true
    }
    Write-Status "Building bcpp (used to regenerate JavaScript binding sources)..." "Cyan"
    if (-not (Test-Path $bcppBuildDir)) {
        New-Item -ItemType Directory -Force -Path $bcppBuildDir | Out-Null
    }
    Push-Location $bcppBuildDir
    try {
        $srcNorm = $srcDir.Replace('\', '/')
        $toolchainSrc = Join-Path $RepoRoot "tools\bcpp"
        # Invoke directly so PowerShell preserves spaces in the generator and paths.
        & $CMAKE_PATH @(
            "-G", $VsGenerator,
            "-A", "x64",
            "-DBCPP_SOURCE_DIR=$srcNorm",
            $toolchainSrc
        ) | Out-Host
        if ($LASTEXITCODE -ne 0) {
            Write-Warning-Status "CMake configure for bcpp failed with exit $LASTEXITCODE"
            return $false
        }
        & $CMAKE_PATH --build . --config Release | Out-Host
        if ($LASTEXITCODE -ne 0) {
            Write-Warning-Status "CMake build for bcpp failed with exit $LASTEXITCODE"
            return $false
        }
    }
    finally {
        Pop-Location
    }
    if (-not (Test-Path $bcppExe)) {
        Write-Warning-Status "bcpp.exe not found after build (expected $bcppExe)"
        return $false
    }
    Write-Success-Status "bcpp built successfully"
    return $true
}

