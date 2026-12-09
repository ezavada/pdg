param([string]$RepositoryRoot, [string]$NodePath = 'node')
$ErrorActionPreference = 'Stop'
# Execute the actual build function with a failing fake compiler process. This
# checks wait budgets and input rejection without requiring MSVC or building Node.
$parseErrors = $null
$ast = [System.Management.Automation.Language.Parser]::ParseFile(
    (Join-Path $RepositoryRoot 'tools/make_ps1'), [ref]$null, [ref]$parseErrors)
if ($parseErrors) { throw ($parseErrors | Out-String) }
# Run both actual Temporal checks through native argument passing. Windows
# PowerShell strips embedded double quotes even inside a single-quoted argument.
$nodeExePath = (Get-Command $NodePath -ErrorAction Stop).Source
$probes = $ast.FindAll({ param($node)
    $node -is [System.Management.Automation.Language.CommandAst] -and
    $node.Extent.Text -match '^& \$nodeExePath -e '
}, $true)
if ($probes.Count -ne 2) { throw 'Expected cache and post-build Temporal probes' }
foreach ($probe in $probes) {
    # The host Node used by tooling tests may predate Temporal. Supply a stand-in
    # so this test isolates argument passing; the build checks the real runtime.
    Invoke-Expression ($probe.Extent.Text -replace 'if \(', 'globalThis.Temporal = {}; if (')
    if ($LASTEXITCODE -ne 0) { throw 'Node Temporal probe failed through native argument passing' }
}
Write-Output 'PASS: Windows Node cache and post-build Temporal probes'
$definition = $ast.Find({ param($node)
    $node -is [System.Management.Automation.Language.FunctionDefinitionAst] -and $node.Name -eq 'Build-Node'
}, $true)
Invoke-Expression $definition.Extent.Text
function Ensure-RepoSubmodule { return $true }
function Write-Status { }
function Write-Warning-Status { }
function Write-Success-Status { }
function Write-Error-Status { param($Message) $script:messages += $Message }
function Find-NodePython { return $null }
function Start-Process {
    param($FilePath, $ArgumentList, [switch]$PassThru, [switch]$NoNewWindow)
    $script:compilerLink = $env:LINK
    $process = [pscustomobject]@{Handle=0; ExitCode=1}
    $process | Add-Member ScriptMethod WaitForExit {
        param($milliseconds)
        $script:waitBudget = $milliseconds
        return $true
    }
    return $process
}
$temporary = Join-Path ([IO.Path]::GetTempPath()) ('pdg-node-budget-' + [guid]::NewGuid())
$originalTimeout = $env:PDG_NODE_BUILD_TIMEOUT_MINUTES
$originalProcessors = $env:NUMBER_OF_PROCESSORS
$originalLink = $env:LINK
$originalVsInstall = $env:VSINSTALLDIR
$originalTestVsInstall = $env:PDG_TEST_VSINSTALLATION
$env:LINK = '/NOLOGO'
New-Item -ItemType Directory -Path (Join-Path $temporary 'deps/node/src') -Force | Out-Null
[IO.File]::WriteAllText((Join-Path $temporary 'deps/node/src/node_version.h'),
    "#define NODE_MAJOR_VERSION 26`n#define NODE_MINOR_VERSION 13`n#define NODE_PATCH_VERSION 1`n")
$PdgNodeOutDir = 'missing-node-output'
Push-Location $temporary
try {
    foreach ($minutes in @('', '180', '300', '0', '-1', '1.5', '301', 'invalid')) {
        $env:PDG_NODE_BUILD_TIMEOUT_MINUTES = $minutes
        $script:waitBudget = $null
        $script:compilerLink = $null
        $script:messages = @()
        $status = Build-Node -Config Release -MSBUILD_PATH 'unused'
        if ($status -ne 1) { throw "Unexpected fake-build result for '$minutes': $status" }
        if ($minutes -in @('', '180', '300')) {
            $expected = if ($minutes) { [int]$minutes * 60000 } else { 3600000 }
            if ($script:waitBudget -ne $expected) { throw "Incorrect wait budget for '$minutes'" }
            if ($env:NUMBER_OF_PROCESSORS -ne $originalProcessors) { throw 'Processor count was not restored' }
            if ($script:compilerLink -ne '/NOLOGO /DEFAULTLIB:Synchronization.lib') {
                throw 'Node compiler did not inherit the SDK synchronization library and caller LINK options'
            }
            if ($env:LINK -ne '/NOLOGO') { throw 'Caller LINK options were not restored' }
        } else {
            if ($null -ne $script:waitBudget) { throw "Invalid budget '$minutes' reached the compiler" }
            if (-not ($script:messages -match 'integer between 1 and 300')) { throw 'Missing invalid-budget diagnostic' }
        }
    }
    Write-Output 'PASS: Windows Node cold-build timeout defaults, CI override and invalid budgets'
    Write-Output 'PASS: Windows Node SDK synchronization linkage and caller environment restoration'

    $moduleAst = [System.Management.Automation.Language.Parser]::ParseFile(
        (Join-Path $RepositoryRoot 'tools/make-node-module.ps1'), [ref]$null, [ref]$parseErrors)
    if ($parseErrors) { throw ($parseErrors | Out-String) }
    $discovery = $moduleAst.Find({ param($node)
        $node -is [System.Management.Automation.Language.FunctionDefinitionAst] -and $node.Name -eq 'Resolve-VsDevCmd'
    }, $true)
    Invoke-Expression $discovery.Extent.Text
    $enterprise = Join-Path $temporary 'Visual Studio/2022/Enterprise'
    $devCmd = Join-Path $enterprise 'Common7/Tools/VsDevCmd.bat'
    New-Item -ItemType Directory -Path (Split-Path $devCmd) -Force | Out-Null
    [IO.File]::WriteAllText($devCmd, '@exit /b 0')
    $fakeVsWhere = Join-Path $temporary 'fake-vswhere.ps1'
    [IO.File]::WriteAllText($fakeVsWhere, @'
if (($args -join ' ') -notmatch '-products \* -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64') {
    throw 'Discovery must request C++ tools across all Visual Studio products'
}
$global:LASTEXITCODE = 0
$env:PDG_TEST_VSINSTALLATION
'@)
    $env:VSINSTALLDIR = $null
    $env:PDG_TEST_VSINSTALLATION = $enterprise
    if ((Resolve-VsDevCmd -VsWhere $fakeVsWhere) -ne $devCmd) { throw 'Enterprise installation discovery failed' }
    $env:VSINSTALLDIR = $enterprise
    if ((Resolve-VsDevCmd -VsWhere 'unused') -ne $devCmd) { throw 'Configured developer installation was ignored' }
    Write-Output 'PASS: Node module discovers Enterprise C++ tools and configured developer environments'
    $sdkDiscovery = $moduleAst.Find({ param($node)
        $node -is [System.Management.Automation.Language.FunctionDefinitionAst] -and $node.Name -eq 'Resolve-WindowsSdkVersion'
    }, $true)
    Invoke-Expression $sdkDiscovery.Extent.Text
    $sdkRoot = Join-Path $temporary 'Windows Kits/10/Lib'
    foreach ($sdkName in @('wdf', '10.0.9.0', '10.0.26100.0')) {
        New-Item -ItemType Directory -Path (Join-Path $sdkRoot $sdkName) -Force | Out-Null
    }
    if ((Resolve-WindowsSdkVersion -SdkRoot $sdkRoot) -ne '10.0.26100.0') {
        throw 'SDK discovery must ignore driver directories and sort version numbers numerically'
    }
    Write-Output 'PASS: Windows SDK discovery ignores non-version directories'
} finally {
    Pop-Location
    $env:PDG_NODE_BUILD_TIMEOUT_MINUTES = $originalTimeout
    $env:NUMBER_OF_PROCESSORS = $originalProcessors
    $env:LINK = $originalLink
    $env:VSINSTALLDIR = $originalVsInstall
    $env:PDG_TEST_VSINSTALLATION = $originalTestVsInstall
    $temporaryRoot = [IO.Path]::GetFullPath([IO.Path]::GetTempPath())
    if (-not [IO.Path]::GetFullPath($temporary).StartsWith($temporaryRoot, [StringComparison]::OrdinalIgnoreCase)) {
        throw 'Refusing cleanup outside the temporary directory'
    }
    Remove-Item -LiteralPath $temporary -Recurse -Force
}
