param(
    [ValidateSet("Debug", "Release")]
    [string]$Config = "Release"
)

$ErrorActionPreference = "Stop"

$repoRoot = Split-Path -Parent $PSScriptRoot
$pdgArch = switch ($env:PROCESSOR_ARCHITECTURE) {
    "ARM64" { "arm64" }
    "AMD64" { "x86_64" }
    default { $env:PROCESSOR_ARCHITECTURE.ToLowerInvariant() }
}
$nodeModuleBuildRoot = Join-Path $repoRoot "build\win32\$pdgArch\node-module"
$nodeOutDir = Join-Path $repoRoot "build\win32\$pdgArch\node\out"
$submoduleHelperPath = Join-Path $PSScriptRoot "submodules.ps1"
. $submoduleHelperPath
$targetDir = Join-Path $nodeModuleBuildRoot "package"
$installDir = Join-Path $nodeModuleBuildRoot "install"
$npmCacheDir = Join-Path $nodeModuleBuildRoot "npm-cache"
$version = (Get-Content -Raw (Join-Path $repoRoot "VERSION")).Trim()
$packageArchive = Join-Path $targetDir "pdg-$version.tgz"

if (-not (Ensure-RepoSubmodule -RepoRoot $repoRoot -SubmodulePath "deps/node" -SentinelRelativePath "deps\node\src\node_version.h" -DisplayName "Node.js source checkout")) {
    throw "Node.js source checkout is required."
}

function Resolve-NodeExecutable {
    param([string]$BuildConfig)

    $candidates = @(
        (Join-Path $repoRoot "tools\node.exe"),
        (Join-Path $nodeOutDir "$BuildConfig\node.exe"),
        (Join-Path $repoRoot "deps\node\Release\node.exe")
    )

    foreach ($candidate in $candidates) {
        if (Test-Path $candidate) {
            return $candidate
        }
    }

    $systemNode = Get-Command node -ErrorAction SilentlyContinue
    if ($systemNode) { return $systemNode.Source }
    throw "Could not find Node.js. Install Node.js or build the node target."
}

function Resolve-NpmCli {
    $candidates = @(
        (Join-Path $repoRoot "tools\npm\bin\npm-cli.js"),
        (Join-Path $repoRoot "node_modules\npm\bin\npm-cli.js")
    )

    foreach ($candidate in $candidates) {
        if (Test-Path $candidate) {
            return $candidate
        }
    }

    $systemNpm = Get-Command npm -ErrorAction SilentlyContinue
    if ($systemNpm) {
        $npmCli = Join-Path (Split-Path -Parent $systemNpm.Source) 'node_modules\npm\bin\npm-cli.js'
        if (Test-Path $npmCli) { return $npmCli }
    }
    throw "Could not find npm-cli.js; install Node.js with npm."
}

function Resolve-VsDevCmd {
    param([string]$VsWhere)

    if ($env:VSINSTALLDIR) {
        $configured = Join-Path $env:VSINSTALLDIR 'Common7\Tools\VsDevCmd.bat'
        if (Test-Path $configured) { return $configured }
    }
    if (-not $VsWhere) {
        $VsWhere = Join-Path ${env:ProgramFiles(x86)} 'Microsoft Visual Studio\Installer\vswhere.exe'
    }
    if (Test-Path $VsWhere) {
        $installation = & $VsWhere -latest -products '*' -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
        if ($LASTEXITCODE -eq 0 -and $installation) {
            $discovered = Join-Path $installation 'Common7\Tools\VsDevCmd.bat'
            if (Test-Path $discovered) { return $discovered }
        }
    }
    $candidates = @(
        "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\Tools\VsDevCmd.bat",
        "C:\Program Files\Microsoft Visual Studio\2022\BuildTools\Common7\Tools\VsDevCmd.bat",
        "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\Common7\Tools\VsDevCmd.bat"
    )

    foreach ($candidate in $candidates) {
        if (Test-Path $candidate) {
            return $candidate
        }
    }

    throw "Could not find a Visual Studio developer command script."
}

function Resolve-WindowsSdkVersion {
    param([string]$SdkRoot = "C:\Program Files (x86)\Windows Kits\10\Lib")
    if (-not (Test-Path $SdkRoot)) {
        return $null
    }

    $sdkDirectory = Get-ChildItem -LiteralPath $SdkRoot -Directory |
        Where-Object {
            $parsedVersion = $null
            [version]::TryParse($_.Name, [ref]$parsedVersion)
        } |
        Sort-Object { [version]$_.Name } -Descending |
        Select-Object -First 1
    if ($sdkDirectory) {
        return $sdkDirectory.Name
    }

    return $null
}

function Set-TemporaryEnvironment {
    param([hashtable]$Values)

    $previousValues = @{}
    foreach ($name in $Values.Keys) {
        $previousValues[$name] = [System.Environment]::GetEnvironmentVariable($name, "Process")
        [System.Environment]::SetEnvironmentVariable($name, $Values[$name], "Process")
    }
    return $previousValues
}

function Initialize-NodeGypSdk {
    # node-gyp expects headers and $(Configuration)/node.lib under one root.
    # Keep this view outside the source submodule and share the cached headers
    # and static libraries. Recreate the small import library from the exact
    # executable, so a cache hit does not require Node's intermediate outputs.
    $sdkRoot = Join-Path $nodeModuleBuildRoot 'node-sdk'
    New-Item -ItemType Directory -Path $sdkRoot -Force | Out-Null
    foreach ($name in @('src', 'deps')) {
        $link = Join-Path $sdkRoot $name
        if (-not (Test-Path $link)) {
            New-Item -ItemType Junction -Path $link -Target (Join-Path $repoRoot "deps/node/$name") | Out-Null
        }
    }
    Copy-Item -LiteralPath (Join-Path $repoRoot 'deps/node/common.gypi') -Destination $sdkRoot -Force
    $configurationDirectory = Join-Path $sdkRoot $Config
    New-Item -ItemType Directory -Path $configurationDirectory -Force | Out-Null
    $libraryDirectory = Join-Path $sdkRoot "out/$Config/lib"
    New-Item -ItemType Directory -Path (Split-Path $libraryDirectory) -Force | Out-Null
    if (-not (Test-Path $libraryDirectory)) {
        New-Item -ItemType Junction -Path $libraryDirectory -Target (Join-Path $nodeOutDir 'Release/lib') | Out-Null
    }
    $developerCommand = 'call "' + $vsDevCmd + '" -arch=amd64 -host_arch=amd64 >nul && '
    $exports = & cmd.exe /d /s /c ($developerCommand + 'dumpbin /nologo /exports "' + $nodeExe + '"')
    if ($LASTEXITCODE -ne 0) { throw 'Could not read the built Node executable exports.' }
    $symbols = @($exports | ForEach-Object {
        if ($_ -match '^\s+\d+\s+[0-9A-Fa-f]+\s+[0-9A-Fa-f]+\s+(\S+)') { $Matches[1] }
    })
    if ($symbols.Count -lt 100) { throw 'The built Node executable has no usable export table.' }
    $definition = Join-Path $configurationDirectory 'node.def'
    @('LIBRARY node.exe', 'EXPORTS') + $symbols | Set-Content -LiteralPath $definition -Encoding ascii
    $importLibrary = Join-Path $configurationDirectory 'node.lib'
    & cmd.exe /d /s /c ($developerCommand + 'lib /nologo /machine:x64 /def:"' + $definition + '" /out:"' + $importLibrary + '"') | Out-Host
    if ($LASTEXITCODE -ne 0) { throw 'Could not create the built Node executable import library.' }
    return $sdkRoot
}

function Restore-TemporaryEnvironment {
    param([hashtable]$PreviousValues)

    foreach ($name in $PreviousValues.Keys) {
        [System.Environment]::SetEnvironmentVariable($name, $PreviousValues[$name], "Process")
    }
}

function Initialize-InstallWorkspace {
    param([string]$Path)

    if (Test-Path $Path) {
        Remove-Item -LiteralPath $Path -Recurse -Force
    }

    New-Item -ItemType Directory -Path $Path -Force | Out-Null

    $installPackageJson = @'
{
  "name": "pdg-node-install",
  "private": true
}
'@
    Set-Content -LiteralPath (Join-Path $Path "package.json") -Value $installPackageJson
}

function Invoke-Npm {
    param(
        [string]$WorkingDirectory,
        [string[]]$Arguments,
        [hashtable]$Environment = @{},
        [switch]$UseVsDevCmd
    )

    Push-Location $WorkingDirectory
    $previousValues = Set-TemporaryEnvironment $Environment
    try {
        if ($UseVsDevCmd) {
            $quotedArgs = $Arguments | ForEach-Object { '"' + $_ + '"' }
            $commandParts = @(
                'call "' + $script:vsDevCmd + '" -arch=amd64 -host_arch=amd64 >nul'
            )
            if ($script:windowsSdkVersion) {
                $commandParts += 'set "WindowsTargetPlatformVersion=' + $script:windowsSdkVersion + '"'
            }
            $commandParts += 'set "PATH=' + $script:nodeDir + ';%PATH%"'
            $commandParts += '"' + $script:nodeExe + '" "' + $script:npmCli + '" ' + ($quotedArgs -join ' ')
            $process = Start-Process -FilePath "cmd.exe" -ArgumentList @("/d", "/s", "/c", ($commandParts -join " && ")) -PassThru -NoNewWindow
            # Retain the handle for reliable ExitCode reads in Windows PowerShell.
            $null = $process.Handle
            $process.WaitForExit()
            if ($process.ExitCode -ne 0) {
                throw "npm exited with code $($process.ExitCode) while running: $($Arguments -join ' ')"
            }
        }
        else {
            & $script:nodeExe $script:npmCli @Arguments
            if ($LASTEXITCODE -ne 0) {
                throw "npm exited with code $LASTEXITCODE while running: $($Arguments -join ' ')"
            }
        }
    }
    finally {
        Restore-TemporaryEnvironment $previousValues
        Pop-Location
    }
}

$nodeExe = Resolve-NodeExecutable -BuildConfig $Config
$npmCli = Resolve-NpmCli
$nodeDir = Split-Path -Parent $nodeExe
$vsDevCmd = Resolve-VsDevCmd
$vsInstallation = Split-Path -Parent (Split-Path -Parent (Split-Path -Parent $vsDevCmd))
$windowsSdkVersion = Resolve-WindowsSdkVersion
$nodeGypSdk = Initialize-NodeGypSdk
New-Item -ItemType Directory -Path $npmCacheDir -Force | Out-Null
$npmEnvironment = @{
    "npm_config_loglevel" = "error"
    "npm_config_nodedir" = $nodeGypSdk
    "npm_config_cache" = $npmCacheDir
    "npm_config_msvs_version" = $vsInstallation
    "PDG_NODE_BUILD_CONFIG" = $Config
    "PATH" = "$nodeDir;$env:PATH"
}
$featureFile = Join-Path $repoRoot '.pdg-features.json'
if (Test-Path $featureFile) {
    $features = Get-Content -Raw $featureFile | ConvertFrom-Json
    if ($features.WebTransport.Enabled -and $features.WebTransport.Cache) {
        $sourceLinks = Join-Path $nodeModuleBuildRoot 'webtransport-sources'
        New-Item -ItemType Directory -Path $sourceLinks -Force | Out-Null
        foreach ($name in @('picoquic','picotls','mbedtls')) {
            $link = Join-Path $sourceLinks $name
            if (Test-Path $link) { [System.IO.Directory]::Delete($link) }
            $source = Join-Path $features.WebTransport.Cache ($name + $features.WebTransport.Suffix)
            New-Item -ItemType Junction -Path $link -Target $source | Out-Null
        }
        $npmEnvironment['PDG_WEBTRANSPORT_SOURCES'] = $sourceLinks
    }
    foreach ($name in @('Sound','Chipmunk','Spriter','WebTransport')) {
        $npmEnvironment['PDG_GYP_' + $name.ToUpperInvariant()] = $(if ($features.$name.Enabled) { '1' } else { '0' })
    }
}
if ($Config -eq "Debug") {
    $npmEnvironment["npm_config_debug"] = "true"
}

Write-Host "Packaging the PDG Node.js module..." -ForegroundColor Cyan
& (Join-Path $PSScriptRoot "copy-node-module-source.ps1") -TargetDir $targetDir -NodeExecutable $nodeExe

Invoke-Npm -WorkingDirectory $targetDir -Arguments @("pack") -Environment $npmEnvironment

if (-not (Test-Path $packageArchive)) {
    throw "Expected package archive was not produced: $packageArchive"
}

Write-Host "Installing the packaged module into node_modules..." -ForegroundColor Cyan
Initialize-InstallWorkspace -Path $installDir
Invoke-Npm -WorkingDirectory $installDir -Arguments @("install", "--no-save", "--foreground-scripts", $packageArchive) -Environment $npmEnvironment -UseVsDevCmd

$builtModuleDir = Join-Path $installDir "node_modules\pdg"
$builtModulePath = if ($Config -eq "Debug") {
    Join-Path $builtModuleDir "build\Debug\pdg.node"
}
else {
    Join-Path $builtModuleDir "build\Release\pdg.node"
}

if (-not (Test-Path $builtModulePath)) {
    throw "Expected native module was not produced: $builtModulePath"
}

Write-Host "Syncing the installed module into the repo node_modules..." -ForegroundColor Cyan
$repoNodeModulesDir = Join-Path $repoRoot "node_modules"
$repoBuiltModuleDir = Join-Path $repoNodeModulesDir "pdg"
New-Item -ItemType Directory -Path $repoNodeModulesDir -Force | Out-Null
Remove-Item -LiteralPath $repoBuiltModuleDir -Recurse -Force -ErrorAction SilentlyContinue
Copy-Item -LiteralPath $builtModuleDir -Destination $repoNodeModulesDir -Recurse -Force
$builtModuleDir = $repoBuiltModuleDir
$builtModulePath = if ($Config -eq "Debug") {
    Join-Path $builtModuleDir "build\Debug\pdg.node"
}
else {
    Join-Path $builtModuleDir "build\Release\pdg.node"
}

Write-Host "Testing the installed module..." -ForegroundColor Cyan
Invoke-Npm -WorkingDirectory $builtModuleDir -Arguments @("test") -Environment $npmEnvironment

Write-Host ""
Write-Host "Done with PDG Node.js Module" -ForegroundColor Green
Write-Host $packageArchive
Write-Host $builtModulePath
