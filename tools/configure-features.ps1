$script:PDGFeatureRepoRoot = Split-Path -Parent $PSScriptRoot
# Windows feature resolution. Called after the base compiler/tool checks.
function ConvertTo-CMakeBool([bool]$Value) { if ($Value) { 'ON' } else { 'OFF' } }
function Disable-PDGFeature([string]$Name, [string]$Reason) {
    $pdgFeatures[$Name].Enabled = $false
    $pdgFeatures[$Name].Reason = $Reason
    if ($pdgFeatures[$Name].Mode -eq 'ON') { $script:PDGConfigFailed = $true }
}
function Require-PDGDependency([string]$Name, [scriptblock]$Probe, [string]$Url, [string]$Install) {
    if (& $Probe) { return }
    $pdgFeatures[$Name].Url = $Url
    $pdgFeatures[$Name].Install = $Install
    Write-Host "$Name missing dependency: $Url"
    if ($Install) { Write-Host "Manual installation: $Install" }
    $reason = 'Dependency missing'
    if ($Install -and -not $SkipInstall -and -not $ConfigureOnly) {
        if ((Read-Host "Run '$Install'? [y/N]") -match '^(y|yes)$') {
            Invoke-Expression $Install
            $installStatus = $LASTEXITCODE
            Refresh-Path
            if ($installStatus -eq 0 -and (& $Probe)) { return }
            $reason = 'Dependency missing (installation failed)'
        }
        else {
            $reason = 'Dependency missing (installation declined)'
        }
    }
    Disable-PDGFeature $Name $reason
}
function Save-PDGFeatures {
    if ($script:PDGConfigFailed) {
        $reasons = foreach ($name in $pdgFeatures.Keys) {
            if ($pdgFeatures[$name].Mode -eq 'ON' -and -not $pdgFeatures[$name].Enabled) {
                "$name unavailable: $($pdgFeatures[$name].Reason). Rerun .\configure.ps1 -$name ON after installing dependencies."
            }
        }
        if ($reasons) { $reasons | Set-Content (Join-Path $PDGFeatureRepoRoot '.pdg-config-failed') }
    }
    $pdgFeatures | ConvertTo-Json -Depth 5 | Set-Content (Join-Path $PDGFeatureRepoRoot '.pdg-features.json')
    Copy-Item (Join-Path $PDGFeatureRepoRoot 'tools\make_ps1') (Join-Path $PDGFeatureRepoRoot 'make.ps1') -Force
}
function Show-PDGFeatures {
    Write-Host 'Excluded features:'
    Write-Host 'Dependency reference: https://github.com/ezavada/pdg#building-from-source'
    foreach ($name in $pdgFeatures.Keys) {
        $state = $pdgFeatures[$name]
        if (-not $state.Enabled) {
            Write-Host "  ${name}: no - $($state.Reason)"
            Write-Host "    Enable: .\configure.ps1 -$name ON"
            if ($state.Url) { Write-Host "    Dependencies: $($state.Url)" }
            if ($state.Install) { Write-Host "    Install: $($state.Install)" }
        }
    }
}
function Initialize-PDGFeatures {
    $script:pdgFeatures = @{}
    $script:PDGConfigFailed = $false
    if ($Headless) { $Graphics = 'OFF' }
    if ($EnableInterfaceTools) { $BindingsGen = 'ON'; $Bcpp = 'ON' }
    if ($SkipInterfaceTools) { $BindingsGen = 'OFF' }
    foreach ($name in @('Sound','Graphics','Node','Ios','Chipmunk','Spriter','BindingsGen','DocsGen','Bcpp','Glfw','Jsc','PureJs','WebTransport','Xcode','Simd')) {
        $mode = Get-Variable -Name $name -ValueOnly
        $pdgFeatures[$name] = @{ Mode = $mode; Enabled = ($mode -ne 'OFF'); Reason = ''; Url = 'https://github.com/ezavada/pdg#building-from-source'; Install = '' }
        if ($mode -eq 'OFF') { $pdgFeatures[$name].Reason = 'Deliberately disabled by configure' }
    }
    foreach ($tool in @(
        @{ Missing = $script:CMakeMissing; Names = @('Node','Graphics','Glfw','Chipmunk','Bcpp','BindingsGen','DocsGen'); Reason = 'CMake missing'; Url = 'https://cmake.org/download/'; Install = 'winget install --id Kitware.CMake' },
        @{ Missing = $script:CompilerMissing; Names = @('Node','Graphics','Glfw','Chipmunk','Bcpp','BindingsGen'); Reason = 'Visual Studio C++ compiler missing'; Url = 'https://visualstudio.microsoft.com/downloads/'; Install = 'winget install --id Microsoft.VisualStudio.2022.BuildTools' },
        @{ Missing = $script:SdkMissing; Names = @('Node','Graphics','Glfw','Chipmunk','Bcpp','BindingsGen'); Reason = 'Windows SDK missing'; Url = 'https://developer.microsoft.com/windows/downloads/windows-sdk/'; Install = 'winget install --id Microsoft.WindowsSDK.10.0.22621' }
    )) {
        if ($tool.Missing) {
            foreach ($name in $tool.Names) {
                if ($name -eq 'Bcpp' -and ((Test-Command bcpp) -or (Test-Path (Join-Path $PDGFeatureRepoRoot "$pdgBuildRoot\bcpp\Release\bcpp.exe")))) { continue }
                if ($pdgFeatures[$name].Enabled) {
                    $pdgFeatures[$name].Url = $tool.Url
                    $pdgFeatures[$name].Install = $tool.Install
                    Disable-PDGFeature $name $tool.Reason
                }
            }
        }
    }
    foreach ($name in @('Ios','Jsc','PureJs','Xcode')) {
        if ($pdgFeatures[$name].Enabled) { Disable-PDGFeature $name 'Target unsupported by the Windows make frontend' }
    }
    if ($ConfigureOnly -and -not (Test-Command nasm)) { $script:NASMMissing = $true }
    if ($script:NASMMissing -and $pdgFeatures.Simd.Enabled) {
        $pdgFeatures.Simd.Url = 'https://www.nasm.us/'
        $pdgFeatures.Simd.Install = 'winget install --id NASM.NASM'
        Disable-PDGFeature Simd 'NASM missing; JPEG SIMD disabled'
    }
    if ($pdgFeatures.Node.Enabled) {
        if ($script:NodePythonMissing) { Disable-PDGFeature Node 'Python 3.9 through 3.14 unavailable' }
        Require-PDGDependency Node { Test-Path 'deps\node\src\node_version.h' } 'https://nodejs.org/en/download' 'git submodule update --init deps/node'
    }
    if ($pdgFeatures.Spriter.Enabled) {
        Require-PDGDependency Spriter { Test-Path 'deps\SpriterPlusPlus\spriterengine\spriterengine.h' } 'https://github.com/lucidspriter/SpriterPlusPlus' 'git submodule update --init deps/SpriterPlusPlus'
    }
    if ($pdgFeatures.Chipmunk.Enabled) {
        Require-PDGDependency Chipmunk { Test-Path 'deps\chipmunk\CMakeLists.txt' } 'https://chipmunk-physics.net/' ''
    }
    if ($pdgFeatures.Glfw.Enabled) {
        Require-PDGDependency Glfw { Test-Path 'deps\glfw\CMakeLists.txt' } 'https://www.glfw.org/download.html' ''
        if (-not $pdgFeatures.Graphics.Enabled) { Disable-PDGFeature Glfw 'Graphics disabled; add -Graphics ON' }
    }
    if ($pdgFeatures.Graphics.Enabled -and -not $pdgFeatures.Glfw.Enabled) { Disable-PDGFeature Graphics 'GLFW unavailable; add -Glfw ON' }
    if ($pdgFeatures.Bcpp.Enabled) {
        Require-PDGDependency Bcpp { (Test-Command bcpp) -or (Test-Path "$pdgBuildRoot\bcpp\Release\bcpp.exe") -or (Test-Path "tools\bcpp.tar.zip") } 'https://invisible-island.net/bcpp/' ''
    }
    if ($pdgFeatures.BindingsGen.Enabled -and -not $pdgFeatures.Node.Enabled) { Disable-PDGFeature BindingsGen 'Native Node configuration unavailable; add -Node ON' }
    if ($pdgFeatures.BindingsGen.Enabled -and $script:NodePythonMissing) { Disable-PDGFeature BindingsGen 'Python unavailable' }
    if ($pdgFeatures.BindingsGen.Enabled -and -not $pdgFeatures.Bcpp.Enabled) { Disable-PDGFeature BindingsGen 'bcpp unavailable; add -Bcpp ON' }
    if ($pdgFeatures.DocsGen.Enabled) {
        Require-PDGDependency DocsGen { (Test-Command doxygen) -and (Test-Command dot) -and (Test-Command node) -and (Test-Command npm) -and (Test-Command bash) } 'https://www.doxygen.nl/download.html' 'winget install --id DimitriVanHeesch.Doxygen; winget install --id Graphviz.Graphviz; winget install --id OpenJS.NodeJS.LTS; winget install --id Git.Git'
    }
    if ($pdgFeatures.WebTransport.Enabled) {
        $cache = Join-Path $PDGFeatureRepoRoot 'build\webtransport\sources'
        $suffix = ''
        $legacy = Join-Path $PDGFeatureRepoRoot "build\webtransport\desktop-win32\$pdgArch\_deps"
        if ($env:PDG_WEBTRANSPORT_SOURCES) { $cache = $env:PDG_WEBTRANSPORT_SOURCES }
        elseif (Test-Path (Join-Path $legacy 'picoquic-src\picoquic\picoquic.h')) { $cache = $legacy; $suffix = '-src' }
        $probe = { (Test-Path (Join-Path $cache "picoquic$suffix\picoquic\picoquic.h")) -and (Test-Path (Join-Path $cache "picotls$suffix\include\picotls.h")) -and (Test-Path (Join-Path $cache "mbedtls$suffix\include\mbedtls\ssl.h")) }
        $install = '$env:PDG_WEBTRANSPORT_DESTINATION=' + "'" + $cache.Replace("'", "''") + "'; node .\tools\node-pdg\prepare-webtransport.js"
        Require-PDGDependency WebTransport $probe 'https://github.com/private-octopus/picoquic' $install
        $pdgFeatures.WebTransport.Cache = $cache
        $pdgFeatures.WebTransport.Suffix = $suffix
    }
    Set-Variable -Name Headless -Value (-not $pdgFeatures.Graphics.Enabled) -Scope Script
    if ($pdgFeatures.Sound.Mode -eq 'AUTO' -and $Headless) { Disable-PDGFeature Sound 'AUTO sound disabled for headless build' }
    if (-not $pdgFeatures.Sound.Enabled) { Set-Variable -Name Sound -Value OFF -Scope Script }
    Save-PDGFeatures
    if ($script:PDGConfigFailed) { Show-PDGFeatures; exit 1 }
}
