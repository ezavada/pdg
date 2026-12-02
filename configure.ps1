# PDG Dependency Installation Script (Visual Studio Build Tools + ClangCL)
# PowerShell script to install all required dependencies for PDG development

param(
    [switch]$Force,
    [switch]$Help,
    [switch]$SkipInstall,
    [switch]$ConfigureOnly,
    [switch]$SkipInterfaceTools,
    [switch]$EnableInterfaceTools,
    [switch]$Headless,
    [ValidateSet("AUTO", "ON", "OFF")][string]$Sound = "AUTO",
    [ValidateSet("AUTO", "ON", "OFF")][string]$Graphics = "AUTO",
    [ValidateSet("AUTO", "ON", "OFF")][string]$Node = "AUTO",
    [ValidateSet("AUTO", "ON", "OFF")][string]$Ios = "AUTO",
    [ValidateSet("AUTO", "ON", "OFF")][string]$Chipmunk = "AUTO",
    [ValidateSet("AUTO", "ON", "OFF")][string]$Spriter = "AUTO",
    [ValidateSet("AUTO", "ON", "OFF")][string]$BindingsGen = "AUTO",
    [ValidateSet("AUTO", "ON", "OFF")][string]$DocsGen = "AUTO",
    [ValidateSet("AUTO", "ON", "OFF")][string]$Bcpp = "AUTO",
    [ValidateSet("AUTO", "ON", "OFF")][string]$Glfw = "AUTO",
    [ValidateSet("AUTO", "ON", "OFF")][string]$Jsc = "AUTO",
    [ValidateSet("AUTO", "ON", "OFF")][string]$PureJs = "AUTO",
    [ValidateSet("AUTO", "ON", "OFF")][string]$WebTransport = "AUTO",
    [ValidateSet("AUTO", "ON", "OFF")][string]$Xcode = "AUTO",
    [ValidateSet("AUTO", "ON", "OFF")][string]$Simd = "AUTO"
)

$pdgArch = switch ($env:PROCESSOR_ARCHITECTURE) {
    "ARM64" { "arm64" }
    "AMD64" { "x86_64" }
    default { $env:PROCESSOR_ARCHITECTURE.ToLowerInvariant() }
}
$pdgBuildRoot = "build\win32\$pdgArch"
$pdgMainBuildDir = "$pdgBuildRoot\pdg"
$pdgNodeOutDir = Join-Path $PSScriptRoot "$pdgBuildRoot\node\out"

# Function to display help
function Show-Help {
    Write-Host "PDG Dependency Installation Script (Visual Studio + ClangCL)" -ForegroundColor Cyan
    Write-Host "=============================================================" -ForegroundColor Cyan
    Write-Host ""
    Write-Host "Usage: .\configure.ps1 [options]" -ForegroundColor Yellow
    Write-Host ""
    Write-Host "Options:" -ForegroundColor Yellow
    Write-Host "  -Force          Force reinstallation even if dependencies are already installed" -ForegroundColor White
    Write-Host "  -SkipInstall    Skip installation and only configure existing dependencies" -ForegroundColor White
    Write-Host "  -ConfigureOnly  Only run configuration steps, skip dependency detection/installation" -ForegroundColor White
    Write-Host "  -EnableInterfaceTools  Enable on-demand bcpp and binding regeneration" -ForegroundColor White
    Write-Host "  -Headless       No windowed graphics or sound." -ForegroundColor White
    Write-Host "  -Sound, -Graphics, -Node, -Ios, -Chipmunk, -Spriter, -BindingsGen,"
    Write-Host "  -DocsGen, -Bcpp, -Glfw, -Jsc, -PureJs, -WebTransport: AUTO, ON, OFF (default AUTO)."
    Write-Host "  -SkipInterfaceTools    Legacy flag; keeps interface tools disabled" -ForegroundColor White
    Write-Host "  -Help           Show this help message" -ForegroundColor White
    Write-Host ""
    Write-Host "This script will install and configure all dependencies required for PDG development:" -ForegroundColor White
    Write-Host "  - CMake (build system)" -ForegroundColor Gray
    Write-Host "  - Visual Studio Build Tools with ClangCL (C++ compiler)" -ForegroundColor Gray
    Write-Host "  - Python (for Node.js build)" -ForegroundColor Gray
    Write-Host "  - Windows SDK (for Windows development)" -ForegroundColor Gray
    Write-Host "  - NASM (assembly compiler for SIMD optimizations)" -ForegroundColor Gray
    Write-Host ""
    Write-Host "This configuration uses Visual Studio Build Tools with ClangCL for maximum" -ForegroundColor White
    Write-Host "compatibility with Node.js v26+ and Windows development." -ForegroundColor White
}

# Show help if requested
if ($Help) {
    Show-Help
    exit 0
}

$submoduleHelperPath = Join-Path $PSScriptRoot "tools\submodules.ps1"
if (-not (Test-Path $submoduleHelperPath)) {
    $submoduleHelperPath = Join-Path $PSScriptRoot "submodules.ps1"
}
. $submoduleHelperPath

# Function to write colored output
function Write-Status {
    param([string]$Message, [string]$Color = "White")
    Write-Host $Message -ForegroundColor $Color
}

function Write-Error-Status {
    param([string]$Message)
    Write-Host "ERROR: $Message" -ForegroundColor Red
}

function Write-Success-Status {
    param([string]$Message)
    Write-Host "SUCCESS: $Message" -ForegroundColor Green
}

function Write-Warning-Status {
    param([string]$Message)
    Write-Host "WARNING: $Message" -ForegroundColor Yellow
}

function Remove-DirectoryJunction {
    param([string]$Path)
    $item = Get-Item -LiteralPath $Path -Force
    if ($item.PSIsContainer) {
        [System.IO.Directory]::Delete($item.FullName)
    }
    else {
        Remove-Item -LiteralPath $item.FullName -Force
    }
}

# Function to check if a command exists
function Test-Command {
    param([string]$Command)
    try {
        Get-Command $Command -ErrorAction Stop | Out-Null
        return $true
    }
    catch {
        return $false
    }
}

# Function to get version of a command
function Get-CommandVersion {
    param([string]$Command, [string]$VersionArg = "--version")
    try {
        $version = & $Command $VersionArg 2>$null | Select-Object -First 1
        return $version
    }
    catch {
        return $null
    }
}

# Function to refresh PATH environment variable
function Refresh-Path {
    param([switch]$Force = $false)
    
    # Check if we already have a manually configured environment
    $hasManualEnv = $env:CC -or $env:CXX -or $env:CMAKE_C_COMPILER -or $env:CMAKE_CXX_COMPILER
    
    if ($hasManualEnv -and -not $Force) {
        Write-Status "Skipping PATH refresh - manual environment detected" "Cyan"
        return
    }
    
    Write-Status "Refreshing PATH environment variable..." "Cyan"
    $machinePath = [System.Environment]::GetEnvironmentVariable("PATH", "Machine")
    $userPath = [System.Environment]::GetEnvironmentVariable("PATH", "User")
    $env:PATH = $machinePath + ";" + $userPath
    Write-Success-Status "PATH refreshed successfully"
}

# Function to wait for PATH updates and retry
function Wait-For-Path-Update {
    param([string]$Command, [int]$MaxRetries = 3, [int]$DelaySeconds = 2)
    
    for ($i = 1; $i -le $MaxRetries; $i++) {
        if (Test-Command $Command) {
            return $true
        }
        
        if ($i -lt $MaxRetries) {
            Write-Status "Waiting for $Command to become available (attempt $i/$MaxRetries)..." "Yellow"
            Start-Sleep -Seconds $DelaySeconds
            Refresh-Path -Force
        }
    }
    
    return $false
}

# Function to find dependency in common installation paths
function Find-DependencyInPaths {
    param([string]$Command, [string[]]$CommonPaths)
    
    foreach ($path in $CommonPaths) {
        if (Test-Path $path) {
            Write-Status "Found $Command at: $path" "Green"
            return $path
        }
    }
    return $null
}

# Function to install dependency via winget
function Install-Dependency {
    param(
        [string]$PackageId,
        [string]$PackageName,
        [string]$Command,
        [string]$VersionArg = "--version",
        [string[]]$CommonPaths = @(),
        [string]$PostInstallMessage = ""
    )
    
    Write-Status "Installing $PackageName via winget..." "Cyan"
    try {
        $installProcess = Start-Process -FilePath "winget" -ArgumentList @("install", $PackageId, "--accept-package-agreements", "--accept-source-agreements", "--silent") -Wait -PassThru -NoNewWindow
        
        if ($installProcess.ExitCode -eq 0) {
            Write-Success-Status "$PackageName installed successfully!"
            
            # Refresh PATH
            Refresh-Path -Force
            
            # Wait for command to become available
            if (Wait-For-Path-Update -Command $Command) {
                Write-Success-Status "$PackageName is now available in PATH!"
                if ($PostInstallMessage) {
                    Write-Status $PostInstallMessage "Cyan"
                }
                return $true
            }
            else {
                # Try to find in common paths
                $foundPath = Find-DependencyInPaths -Command $Command -CommonPaths $CommonPaths
                if ($foundPath) {
                    Write-Success-Status "$PackageName installed at: $foundPath"
                    return $foundPath
                }
                else {
                    Write-Warning-Status "$PackageName installed but not yet available in PATH"
                    Write-Host "You may need to restart your shell." -ForegroundColor Yellow
                    return $true
                }
            }
        }
        else {
            Write-Error-Status "Failed to install $PackageName via winget (exit code: $($installProcess.ExitCode))"
            return $false
        }
    }
    catch {
        Write-Error-Status "Error installing $PackageName`: $($_)"
        return $false
    }
}

# Function to show manual installation instructions
function Show-ManualInstallInstructions {
    param(
        [string]$PackageName,
        [string[]]$WingetCommand,
        [string[]]$ChocoCommand,
        [string]$DownloadUrl,
        [string]$AdditionalInstructions = ""
    )
    
    Write-Host ""
    Write-Host "==========================================" -ForegroundColor Cyan
    Write-Host "$PackageName Installation Required" -ForegroundColor Cyan
    Write-Host "==========================================" -ForegroundColor Cyan
    Write-Host ""
    Write-Host "Please install $PackageName using one of these methods:" -ForegroundColor White
    Write-Host ""
    
    if ($WingetCommand) {
        Write-Host "1. Windows Package Manager (Recommended):" -ForegroundColor Green
        foreach ($cmd in $WingetCommand) {
            Write-Host "   winget install $cmd" -ForegroundColor Gray
        }
        Write-Host ""
    }
    
    if ($ChocoCommand) {
        Write-Host "2. Chocolatey:" -ForegroundColor Green
        foreach ($cmd in $ChocoCommand) {
            Write-Host "   choco install $cmd" -ForegroundColor Gray
        }
        Write-Host ""
    }
    
    if ($DownloadUrl) {
        Write-Host "3. Direct Download:" -ForegroundColor Green
        Write-Host "   $DownloadUrl" -ForegroundColor Gray
        Write-Host ""
    }
    
    if ($AdditionalInstructions) {
        Write-Host "Additional Instructions:" -ForegroundColor Yellow
        Write-Host $AdditionalInstructions -ForegroundColor White
        Write-Host ""
    }
    
    Write-Host "After installing $PackageName, restart your PowerShell session" -ForegroundColor Yellow
    Write-Host "and run this script again." -ForegroundColor Yellow
    Write-Host ""
    Write-Host "==========================================" -ForegroundColor Cyan
}

# Function to check and install CMake
function Check-And-Install-CMake {
    param([string]$LocalVarName = "CMAKE_PATH")
    
    Write-Status "Checking for CMake..." "Cyan"
    
    # Check if CMake is in PATH
    if (Test-Command "cmake") {
        $version = Get-CommandVersion -Command "cmake"
        Write-Status "Found CMake in PATH: $version" "Green"
        Set-Variable -Name $LocalVarName -Value "cmake" -Scope Script
        return $true
    }
    
    # Check common installation paths
    $cmakePaths = @(
        "C:\Program Files\CMake\bin\cmake.exe",
        "C:\Program Files (x86)\CMake\bin\cmake.exe",
        "C:\cmake\bin\cmake.exe"
    )
    
    $foundPath = Find-DependencyInPaths -Command "cmake" -CommonPaths $cmakePaths
    if ($foundPath) {
        Set-Variable -Name $LocalVarName -Value $foundPath -Scope Script
        return $true
    }
    
    if ($SkipInstall) {
        Show-ManualInstallInstructions -PackageName "CMake" -WingetCommand @("Kitware.CMake") -ChocoCommand @("cmake") -DownloadUrl "https://cmake.org/download/"
        return $false
    }
    
    # Ask user if they want to install
    $install = Read-Host "Would you like to install CMake automatically using winget? (y/n)"
    if ($install -eq "y" -or $install -eq "Y") {
        if (Install-Dependency -PackageId "Kitware.CMake" -PackageName "CMake" -Command "cmake" -CommonPaths $cmakePaths) {
            Set-Variable -Name $LocalVarName -Value "cmake" -Scope Script
            return $true
        }
    }
    
    Show-ManualInstallInstructions -PackageName "CMake" -WingetCommand @("Kitware.CMake") -ChocoCommand @("cmake") -DownloadUrl "https://cmake.org/download/"
    return $false
}

# Function to check and install NASM
function Check-And-Install-NASM {
    param([string]$LocalVarName = "NASM_PATH")
    
    Write-Status "Checking for NASM..." "Cyan"
    
    # Check if NASM is in PATH
    if (Test-Command "nasm") {
        $version = Get-CommandVersion -Command "nasm" -VersionArg "-v"
        Write-Status "Found NASM in PATH: $version" "Green"
        Set-Variable -Name $LocalVarName -Value "nasm" -Scope Script
        return $true
    }
    
    # Check common installation paths
    $nasmPaths = @(
        "C:\Users\$env:USERNAME\AppData\Local\bin\NASM\nasm.exe",
        "C:\Program Files\NASM\nasm.exe",
        "C:\Program Files (x86)\NASM\nasm.exe",
        "C:\nasm\nasm.exe"
    )
    
    $foundPath = Find-DependencyInPaths -Command "nasm" -CommonPaths $nasmPaths
    if ($foundPath) {
        Set-Variable -Name $LocalVarName -Value $foundPath -Scope Script
        return $true
    }
    
    if ($SkipInstall) {
        Show-ManualInstallInstructions -PackageName "NASM" -WingetCommand @("NASM.NASM") -ChocoCommand @("nasm") -DownloadUrl "https://www.nasm.us/"
        return $false
    }
    
    # Ask user if they want to install
    $install = Read-Host "Would you like to install NASM automatically using winget? (y/n)"
    if ($install -eq "y" -or $install -eq "Y") {
        if (Install-Dependency -PackageId "NASM.NASM" -PackageName "NASM" -Command "nasm" -CommonPaths $nasmPaths -VersionArg "-v") {
            Set-Variable -Name $LocalVarName -Value "nasm" -Scope Script
            return $true
        }
    }
    
    Show-ManualInstallInstructions -PackageName "NASM" -WingetCommand @("NASM.NASM") -ChocoCommand @("nasm") -DownloadUrl "https://www.nasm.us/"
    return $false
}

# Function to check and install Python
# Node.js build requires Python 3.10 or newer and does not support Python 3.16+
function Check-And-Install-Python {
    param([string]$LocalVarName = "PYTHON_PATH")
    
    Write-Status "Checking for Python (3.10 to 3.15 required; 3.16+ not supported by Node.js)..." "Cyan"
    
    # Returns $true if version is Python 3.10 through 3.15 (rejects < 3.10 and >= 3.16)
    function Test-PythonVersionSupported {
        param([string]$VersionOutput)
        if (-not $VersionOutput -or $VersionOutput -like "*Microsoft Store*") { return $false }
        if ($VersionOutput -match "Python\s+(\d+)\.(\d+)") {
            $major = [int]$Matches[1]
            $minor = [int]$Matches[2]
            if ($major -ne 3) { return $false }
            if ($major -eq 3) {
                if ($minor -lt 10) { return $false }   # 3.10 minimum
                if ($minor -ge 16) { return $false }  # 3.16+ not supported
            }
            return $true
        }
        return $false
    }
    
    # Function to validate Python executable (works and version is 3.10-3.15)
    function Test-PythonExecutable {
        param([string]$Command)
        try {
            # Get the full path to the command
            $fullPath = (Get-Command $Command -ErrorAction Stop).Source
            
            # Skip Windows Store app aliases
            if ($fullPath -like "*WindowsApps*") {
                Write-Status "Skipping Windows Store Python alias: $fullPath" "Yellow"
                return $false
            }
            
            $version = Get-CommandVersion -Command $Command
            if (-not $version) { return $false }
            if (-not (Test-PythonVersionSupported -VersionOutput $version)) {
                if ($version -match "Python\s+3\.(\d+)") {
                    $minor = [int]$Matches[1]
                    if ($minor -lt 10) {
                        Write-Status "Python $version is too old. Node.js requires Python 3.10 or newer." "Yellow"
                    } else {
                        Write-Status "Python $version is not supported by Node.js. Please install Python 3.10-3.15." "Yellow"
                    }
                }
                return $false
            }
            return $true
        }
        catch {
            return $false
        }
    }
    
    # Check if Python is in PATH
    $pythonCommands = @("python", "python3", "py")
    foreach ($cmd in $pythonCommands) {
        if (Test-Command $cmd) {
            if (Test-PythonExecutable $cmd) {
                $version = Get-CommandVersion -Command $cmd
                Write-Status "Found Python in PATH ($cmd): $version" "Green"
                Set-Variable -Name $LocalVarName -Value $cmd -Scope Script
                return $true
            }
        }
    }
    
    # Check common installation paths (3.10-3.15 supported)
    $pythonPaths = @(
        "C:\Users\$env:USERNAME\AppData\Local\Programs\Python\Python315\python.exe",
        "C:\Users\$env:USERNAME\AppData\Local\Programs\Python\Python314\python.exe",
        "C:\Users\$env:USERNAME\AppData\Local\Programs\Python\Python313\python.exe",
        "C:\Users\$env:USERNAME\AppData\Local\Programs\Python\Python312\python.exe",
        "C:\Users\$env:USERNAME\AppData\Local\Programs\Python\Python311\python.exe",
        "C:\Users\$env:USERNAME\AppData\Local\Programs\Python\Python310\python.exe",
        "C:\Python315\python.exe",
        "C:\Python314\python.exe",
        "C:\Python313\python.exe",
        "C:\Python312\python.exe",
        "C:\Python311\python.exe",
        "C:\Python310\python.exe",
        "C:\Program Files\Python315\python.exe",
        "C:\Program Files\Python314\python.exe",
        "C:\Program Files\Python313\python.exe",
        "C:\Program Files\Python312\python.exe",
        "C:\Program Files\Python311\python.exe",
        "C:\Program Files\Python310\python.exe"
    )
    
    foreach ($pythonPath in $pythonPaths) {
        if (Test-Path $pythonPath) {
            try {
                $version = & $pythonPath --version 2>$null
                if ($version -and $version -notlike "*Microsoft Store*" -and (Test-PythonVersionSupported -VersionOutput $version)) {
                    Write-Status "Found Python at: $pythonPath ($version)" "Green"
                    Set-Variable -Name $LocalVarName -Value $pythonPath -Scope Script
                    return $true
                }
            }
            catch {
                # Continue to next path
            }
        }
    }
    
    if ($SkipInstall -or $ConfigureOnly) {
        Show-ManualInstallInstructions -PackageName "Python 3.10-3.15 (Node.js requires 3.10+, does not support 3.16+)" -WingetCommand @("Python.Python.3.15", "Python.Python.3.14", "Python.Python.3.13", "Python.Python.3.12", "Python.Python.3.11") -ChocoCommand @("python") -DownloadUrl "https://www.python.org/downloads/" -AdditionalInstructions "Node.js requires Python 3.10 or newer and does not support Python 3.16+. If you have Python 3.16+ or an older Python (< 3.10), install Python 3.10-3.15 and ensure it appears first in PATH."
        return $false
    }
    
    # Ask user if they want to install
    Write-Status "Node.js build requires Python 3.10-3.15 (3.16+ not supported)." "Gray"
    $install = Read-Host "Would you like to install Python 3.15 automatically using winget? (y/n)"
    if ($install -eq "y" -or $install -eq "Y") {
        if (Install-Dependency -PackageId "Python.Python.3.15" -PackageName "Python 3.15" -Command "python" -CommonPaths $pythonPaths) {
            Set-Variable -Name $LocalVarName -Value "python" -Scope Script
            return $true
        }
    }
    
    Show-ManualInstallInstructions -PackageName "Python 3.10-3.15 (Node.js requires 3.10+, does not support 3.16+)" -WingetCommand @("Python.Python.3.15", "Python.Python.3.14", "Python.Python.3.13", "Python.Python.3.12", "Python.Python.3.11") -ChocoCommand @("python") -DownloadUrl "https://www.python.org/downloads/" -AdditionalInstructions "Node.js requires Python 3.10 or newer and does not support Python 3.16+. If you have Python 3.16+ or an older Python (< 3.10), install Python 3.10-3.15 and ensure it appears first in PATH."
    return $false
}


# Function to download Visual Studio Build Tools installer
function Download-VisualStudioInstaller {
    param([string]$InstallerPath = ".\vs_BuildTools.exe")
    
    if (Test-Path $InstallerPath) {
        Write-Status "Visual Studio Build Tools installer already exists" "Green"
                    return $true
    }
    
    Write-Status "Downloading Visual Studio Build Tools installer..." "Cyan"
    try {
        $downloadUrl = "https://aka.ms/vs/17/release/vs_BuildTools.exe"
        Invoke-WebRequest -Uri $downloadUrl -OutFile $InstallerPath -UseBasicParsing
        Write-Success-Status "Downloaded Visual Studio Build Tools installer"
                        return $true
            }
            catch {
        Write-Error-Status "Failed to download Visual Studio Build Tools installer: $($_)"
    return $false
    }
}

# Function to check Visual Studio components
function Test-VisualStudioComponents {
    param([string]$InstallPath)
    
    $vsWhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
    if (-not (Test-Path $vsWhere)) { return $false }
    
    try {
        # Check if the installation has the required components by checking the installation path directly
        # First, verify the installation exists and has the basic structure
        if (-not (Test-Path $InstallPath)) { return $false }
        
        # Check for the presence of Clang in the expected location
        $clangPath = Join-Path $InstallPath "VC\Tools\Llvm\bin\clang.exe"
        if (-not (Test-Path $clangPath)) { return $false }
        
        # Check for vcvars64.bat which indicates VC tools are installed
        $vcvarsPath = Join-Path $InstallPath "VC\Auxiliary\Build\vcvars64.bat"
        if (-not (Test-Path $vcvarsPath)) { return $false }
        
        # If we get here, the essential components are present
        return $true
    }
    catch {
        return $false
    }
}

# Function to check and install Visual Studio Build Tools with ClangCL
function Check-And-Install-VisualStudio {
    param([string]$LocalVarName = "MSBUILD_PATH")
    
    Write-Status "Checking for Visual Studio Build Tools with ClangCL..." "Cyan"
    
    # Check for Visual Studio compiler using vswhere
    $vsWhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
    if (Test-Path $vsWhere) {
        try {
            # Look for Visual Studio with C++ tools and ClangCL
            $vsInstall = & $vsWhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -requires Microsoft.VisualStudio.Component.VC.Llvm.Clang -property installationPath
            if ($vsInstall) {
                Write-Status "Found Visual Studio with C++ tools and ClangCL at: $vsInstall" "Green"
                $vcvarsPath = Join-Path $vsInstall "VC\Auxiliary\Build\vcvars64.bat"
                if (Test-Path $vcvarsPath) {
                    Set-Variable -Name $LocalVarName -Value $vcvarsPath -Scope Script
                    return $true
                }
            }
            
            # Look for Build Tools with ClangCL
            $buildToolsInstall = & $vsWhere -latest -products * -requires Microsoft.VisualStudio.Workload.VCTools -requires Microsoft.VisualStudio.Component.VC.Llvm.Clang -property installationPath
            if ($buildToolsInstall) {
                # Check if all required components are present
                if (Test-VisualStudioComponents -InstallPath $buildToolsInstall) {
                    Write-Status "Found Visual Studio Build Tools with all required ClangCL components at: $buildToolsInstall" "Green"
                    $vcvarsPath = Join-Path $buildToolsInstall "VC\Auxiliary\Build\vcvars64.bat"
                    if (Test-Path $vcvarsPath) {
                        Set-Variable -Name $LocalVarName -Value $vcvarsPath -Scope Script
                        return $true
                    }
                } else {
                    Write-Status "Found Visual Studio Build Tools but missing some ClangCL components" "Yellow"
                    # Ask if user wants to add missing components
                    if (-not $SkipInstall) {
                        $addComponents = Read-Host "Would you like to add the missing ClangCL components? (y/n)"
                        if ($addComponents -eq "y" -or $addComponents -eq "Y") {
                            return Install-VisualStudioComponents -InstallPath $buildToolsInstall -LocalVarName $LocalVarName
                        } else {
                            # User declined to add components, show manual instructions
                            Show-ManualInstallInstructions -PackageName "Visual Studio Build Tools with ClangCL" -WingetCommand @("Download vs_BuildTools.exe from https://aka.ms/vs/17/release/vs_BuildTools.exe") -DownloadUrl "https://visualstudio.microsoft.com/downloads/" -AdditionalInstructions "Run: vs_BuildTools.exe --quiet --wait --norestart --nocache --add Microsoft.VisualStudio.Workload.VCTools --add Microsoft.VisualStudio.Component.VC.Llvm.Clang --add Microsoft.VisualStudio.Component.VC.Llvm.ClangToolset"
                            return $false
                        }
                    } else {
                        # Skip install mode, show manual instructions
                        Show-ManualInstallInstructions -PackageName "Visual Studio Build Tools with ClangCL" -WingetCommand @("Download vs_BuildTools.exe from https://aka.ms/vs/17/release/vs_BuildTools.exe") -DownloadUrl "https://visualstudio.microsoft.com/downloads/" -AdditionalInstructions "Run: vs_BuildTools.exe --quiet --wait --norestart --nocache --add Microsoft.VisualStudio.Workload.VCTools --add Microsoft.VisualStudio.Component.VC.Llvm.Clang --add Microsoft.VisualStudio.Component.VC.Llvm.ClangToolset"
                        return $false
                    }
                }
            }
        }
        catch {
            Write-Warning-Status "Error checking Visual Studio installations: $($_)"
        }
    }
    
    # No Visual Studio found, need to install
    if ($SkipInstall) {
        Show-ManualInstallInstructions -PackageName "Visual Studio Build Tools with ClangCL" -WingetCommand @("Download vs_BuildTools.exe from https://aka.ms/vs/17/release/vs_BuildTools.exe") -DownloadUrl "https://visualstudio.microsoft.com/downloads/" -AdditionalInstructions "Run: vs_BuildTools.exe --quiet --wait --norestart --nocache --add Microsoft.VisualStudio.Workload.VCTools --add Microsoft.VisualStudio.Component.VC.Llvm.Clang --add Microsoft.VisualStudio.Component.VC.Llvm.ClangToolset"
        return $false
    }
    
    # Ask user if they want to install
    $install = Read-Host "Would you like to install Visual Studio Build Tools with ClangCL automatically? (y/n)"
    if ($install -eq "y" -or $install -eq "Y") {
        return Install-VisualStudioBuildTools -LocalVarName $LocalVarName
    }
    
    Show-ManualInstallInstructions -PackageName "Visual Studio Build Tools with ClangCL" -WingetCommand @("Download vs_BuildTools.exe from https://aka.ms/vs/17/release/vs_BuildTools.exe") -DownloadUrl "https://visualstudio.microsoft.com/downloads/" -AdditionalInstructions "Run: vs_BuildTools.exe --quiet --wait --norestart --nocache --add Microsoft.VisualStudio.Workload.VCTools --add Microsoft.VisualStudio.Component.VC.Llvm.Clang --add Microsoft.VisualStudio.Component.VC.Llvm.ClangToolset"
    return $false
}

# Function to install Visual Studio components to existing installation
function Install-VisualStudioComponents {
    param([string]$InstallPath, [string]$LocalVarName = "MSBUILD_PATH")
    
    Write-Status "Adding missing ClangCL components to existing Visual Studio installation..." "Cyan"
    
    $vsInstallerPath = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vs_installer.exe"
    if (-not (Test-Path $vsInstallerPath)) {
        Write-Error-Status "Visual Studio Installer not found"
        return $false
    }
    
    $modifyArgs = @(
        "modify",
        "--installPath", $InstallPath,
        "--quiet",
        "--norestart",
        "--add", "Microsoft.VisualStudio.Workload.VCTools",
        "--add", "Microsoft.VisualStudio.Component.VC.Llvm.Clang",
        "--add", "Microsoft.VisualStudio.Component.VC.Llvm.ClangToolset",
        "--add", "Microsoft.VisualStudio.Component.VC.Tools.x86.x64" # MSVC v143 - VS 2022 C++ x64/x86 build tools
    )
    
    try {
        $modifyProcess = Start-Process -FilePath $vsInstallerPath -ArgumentList $modifyArgs -Wait -PassThru -NoNewWindow
             
        if ($modifyProcess.ExitCode -eq 0) {
            Write-Success-Status "Successfully added ClangCL components!"
            Start-Sleep -Seconds 3
            Refresh-Path -Force
            
            # Verify installation
            $vsWhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
            if (Test-Path $vsWhere) {
                $buildToolsInstall = & $vsWhere -latest -products * -requires Microsoft.VisualStudio.Workload.VCTools -requires Microsoft.VisualStudio.Component.VC.Llvm.Clang -property installationPath
                if ($buildToolsInstall) {
                    $vcvarsPath = Join-Path $buildToolsInstall "VC\Auxiliary\Build\vcvars64.bat"
                    if (Test-Path $vcvarsPath) {
                        Set-Variable -Name $LocalVarName -Value $vcvarsPath -Scope Script
                        return $true
                    }
                }
            }
            return $true
        }
        else {
            Write-Error-Status "Failed to add components (exit code: $($modifyProcess.ExitCode))"
            return $false
        }
    }
    catch {
        Write-Error-Status "Error adding components: $($_)"
        return $false
    }
}

# Function to install Visual Studio Build Tools from scratch
function Install-VisualStudioBuildTools {
    param([string]$LocalVarName = "MSBUILD_PATH")
    
    Write-Status "Installing Visual Studio Build Tools with C++ workload and ClangCL..." "Cyan"
    
    # Download installer
    if (-not (Download-VisualStudioInstaller)) {
        Write-Error-Status "Failed to download Visual Studio Build Tools installer"
        return $false
    }
    
    # Use direct command-line installation (more reliable than config file)
    $installArgs = @(
        "--passive",
        "--wait", 
        "--norestart",
        "--nocache",
        "--add", "Microsoft.VisualStudio.Workload.VCTools",
        "--add", "Microsoft.VisualStudio.Component.VC.Llvm.Clang",
        "--add", "Microsoft.VisualStudio.Component.VC.Llvm.ClangToolset",
        "--add", "Microsoft.VisualStudio.Component.VC.Tools.x86.x64"
    )
    
    try {
        $installProcess = Start-Process -FilePath ".\vs_BuildTools.exe" -ArgumentList $installArgs -Wait -PassThru -NoNewWindow
               
        if ($installProcess.ExitCode -eq 0) {
            Write-Success-Status "Visual Studio Build Tools with ClangCL installed!"
            Start-Sleep -Seconds 5
            Refresh-Path -Force
            
            # Clean up installer files
            if (Test-Path ".\vs_BuildTools.exe") { Remove-Item ".\vs_BuildTools.exe" -Force }
            
            # Try to find the installation
            $vsWhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
            if (Test-Path $vsWhere) {
                $buildToolsInstall = & $vsWhere -latest -products * -requires Microsoft.VisualStudio.Workload.VCTools -requires Microsoft.VisualStudio.Component.VC.Llvm.Clang -property installationPath
                if ($buildToolsInstall) {
                    $vcvarsPath = Join-Path $buildToolsInstall "VC\Auxiliary\Build\vcvars64.bat"
                    if (Test-Path $vcvarsPath) {
                        Set-Variable -Name $LocalVarName -Value $vcvarsPath -Scope Script
                        return $true
                    }
                }
            }
            return $true
        }
        else {
            Write-Error-Status "Installation failed (exit code: $($installProcess.ExitCode))"
            Show-ManualInstallInstructions -PackageName "Visual Studio Build Tools with ClangCL" -WingetCommand @("Download vs_BuildTools.exe from https://aka.ms/vs/17/release/vs_BuildTools.exe") -DownloadUrl "https://visualstudio.microsoft.com/downloads/" -AdditionalInstructions "Run: vs_BuildTools.exe --quiet --wait --norestart --nocache --add Microsoft.VisualStudio.Workload.VCTools --add Microsoft.VisualStudio.Component.VC.Llvm.Clang --add Microsoft.VisualStudio.Component.VC.Llvm.ClangToolset"
            return $false
        }
    }
    catch {
        Write-Error-Status "Error installing Visual Studio Build Tools: $($_)"
        Show-ManualInstallInstructions -PackageName "Visual Studio Build Tools with ClangCL" -WingetCommand @("Download vs_BuildTools.exe from https://aka.ms/vs/17/release/vs_BuildTools.exe") -DownloadUrl "https://visualstudio.microsoft.com/downloads/" -AdditionalInstructions "Run: vs_BuildTools.exe --quiet --wait --norestart --nocache --add Microsoft.VisualStudio.Workload.VCTools --add Microsoft.VisualStudio.Component.VC.Llvm.Clang --add Microsoft.VisualStudio.Component.VC.Llvm.ClangToolset"
        return $false
    }
}

# Node 26 requires a Windows 11 SDK. Discover newer installed SDKs as well.
function Get-InstalledWindowsSDKs {
    Get-ChildItem 'C:\Program Files (x86)\Windows Kits\10\Lib' -Directory -ErrorAction SilentlyContinue |
        Where-Object { $_.Name -match '^\d+\.\d+\.\d+\.\d+$' -and
            [version]$_.Name -ge [version]'10.0.22000.0' } |
        Sort-Object { [version]$_.Name } -Descending
}

# Function to check Windows SDK
function Check-WindowsSDK {
    param([string]$LocalVarName = "WINDOWS_SDK_AVAILABLE")
    
    Write-Status "Checking for Windows SDK..." "Cyan"
    
    # Check for Windows SDK in common locations, prioritizing newer versions
    # only check for the versions we need to build Node.js v26
    $sdkPaths = @(Get-InstalledWindowsSDKs | ForEach-Object { $_.FullName })
    
    foreach ($path in $sdkPaths) {
        if (Test-Path $path) {
            # Check if it has actual library files, not just metadata
            $libFiles = Get-ChildItem $path -Recurse -Filter "*.lib" -ErrorAction SilentlyContinue
            if ($libFiles.Count -gt 0) {
                Write-Status "Found Windows SDK libraries at: $path" "Green"
                Set-Variable -Name $LocalVarName -Value $true -Scope Script
                return $true
            }
        }
    }
    
    Write-Warning-Status "Windows SDK not found or incomplete"
    Set-Variable -Name $LocalVarName -Value $false -Scope Script
    return $false
}

# Function to install Windows SDK
function Install-WindowsSDK {
    if ($SkipInstall) {
        Show-ManualInstallInstructions -PackageName "Windows SDK" -WingetCommand @("Microsoft.WindowsSDK.10.0.22621", "Microsoft.WindowsSDK.10.0.22000") -DownloadUrl "https://developer.microsoft.com/en-us/windows/downloads/windows-sdk/" -AdditionalInstructions "3. Visual Studio Installer: Install 'Windows 11 SDK' component"
        return $false
    }
    
    $install = Read-Host "Would you like to install Windows SDK automatically using winget? (y/n)"
    if ($install -eq "y" -or $install -eq "Y") {
        Write-Status "Installing Windows SDK via winget..." "Cyan"
        try {
            # Try the latest Windows SDK versions first (22621 for Windows 11 22H2, 22000 for Windows 11)
            $sdkVersions = @("Microsoft.WindowsSDK.10.0.22621", "Microsoft.WindowsSDK.10.0.22000", "Microsoft.WindowsSDK.10.0.26100")
            $installed = $false
            
            foreach ($sdkVersion in $sdkVersions) {
                Write-Status "Attempting to install $sdkVersion..." "Cyan"
                $installProcess = Start-Process -FilePath "winget" -ArgumentList @("install", $sdkVersion, "--accept-package-agreements", "--accept-source-agreements", "--silent") -Wait -PassThru -NoNewWindow
                if ($installProcess.ExitCode -eq 0) {
                    Write-Success-Status "Windows SDK ($sdkVersion) installed successfully!"
                    Write-Host "Please restart your PowerShell session and run this script again." -ForegroundColor Yellow
                    $installed = $true
                    break
                }
                else {
                    Write-Warning-Status "Failed to install $sdkVersion (exit code: $($installProcess.ExitCode)), trying next version..."
                }
            }
            
            if (-not $installed) {
                Write-Error-Status "Failed to install any Windows SDK version via winget"
                return $false
            }
            return $true
        }
        catch {
            Write-Error-Status "Error installing Windows SDK: $($_)"
            return $false
        }
    }
    
    Show-ManualInstallInstructions -PackageName "Windows SDK" -WingetCommand @("Microsoft.WindowsSDK.10.0.22621", "Microsoft.WindowsSDK.10.0.22000") -DownloadUrl "https://developer.microsoft.com/en-us/windows/downloads/windows-sdk/" -AdditionalInstructions "3. Visual Studio Installer: Install 'Windows 11 SDK' component"
    return $false
}

# Function to run CMake configuration
function Invoke-CMakeConfigure {
    param(
        [string]$SourcePath,
        [string]$BuildPath,
        [string]$Generator = "",
        [string[]]$Arguments = @(),
        [switch]$CleanFirst = $false
    )
    
    # Create build directory if it doesn't exist
    if (-not (Test-Path $BuildPath)) {
        New-Item -ItemType Directory -Path $BuildPath -Force | Out-Null
    }
    
    # Clean build directory if requested or if there are cache conflicts
    if ($CleanFirst -or (Test-Path "$BuildPath\CMakeCache.txt")) {
        Write-Status "Cleaning build directory: $BuildPath" "Yellow"
        Remove-Item "$BuildPath\*" -Recurse -Force -ErrorAction SilentlyContinue
    }
    
    # Change to build directory
    Push-Location $BuildPath
    
    try {
        # Build CMake command
        $cmakeArgs = @()
        if ($Generator) {
            $cmakeArgs += "-G", $Generator
        }
        $cmakeArgs += $Arguments
        $cmakeArgs += $SourcePath
        
        Write-Status "Running: $CMAKE_PATH $($cmakeArgs -join ' ')" "Gray"
        
        # Native invocation preserves argument boundaries (notably NASM paths
        # under Program Files) and waits only for CMake itself.
        & $CMAKE_PATH @cmakeArgs
        $cmakeExitCode = $LASTEXITCODE
        
        if ($cmakeExitCode -ne 0) {
            # If it failed due to generator mismatch, try cleaning and retrying
            if ($cmakeExitCode -eq 1 -and (Test-Path "CMakeCache.txt")) {
                Write-Warning-Status "Generator mismatch detected, cleaning and retrying..."
                Remove-Item "CMakeCache.txt" -Force -ErrorAction SilentlyContinue
                Remove-Item "CMakeFiles" -Recurse -Force -ErrorAction SilentlyContinue
                
                # Retry the configuration
                & $CMAKE_PATH @cmakeArgs
                $cmakeExitCode = $LASTEXITCODE
                
                if ($cmakeExitCode -ne 0) {
                    throw "CMake configuration failed with exit code $cmakeExitCode after retry"
                }
            }
            else {
                throw "CMake configuration failed with exit code $cmakeExitCode"
            }
        }
        
        Write-Success-Status "CMake configuration completed"
    }
    finally {
        Pop-Location
    }
}

# Function to copy file if source exists
function Copy-File-If-Exists {
    param(
        [string]$Source,
        [string]$Destination
    )
    
    if (Test-Path $Source) {
        Copy-Item $Source $Destination -Force
        Write-Status "Copied $Source to $Destination" "Gray"
        return $true
    }
    else {
        Write-Warning-Status "Source file not found: $Source"
        return $false
    }
}

# Mark incomplete runs so make cannot reuse an older successful configuration.
Set-Content (Join-Path $PSScriptRoot '.pdg-config-failed') 'Configuration did not complete. Rerun configure.ps1.'
# Main script execution
Write-Host ""
Write-Host "PDG Dependency Installation Script (Visual Studio + ClangCL)" -ForegroundColor Cyan
Write-Host "=============================================================" -ForegroundColor Cyan
Write-Host ""

# Initialize dependency paths
$CMAKE_PATH = ""
$PYTHON_PATH = ""
$MSBUILD_PATH = ""
$NASM_PATH = ""
$WINDOWS_SDK_AVAILABLE = $false

# Refresh PATH to pick up any recently installed tools
Refresh-Path

# winget is only needed when this script is allowed to install dependencies.
# CI and pre-provisioned machines use -SkipInstall (or -ConfigureOnly) and
# should validate the tools already present without requiring a package manager.
if (-not $SkipInstall -and -not $ConfigureOnly -and -not (Test-Command "winget")) {
    Write-Warning-Status "winget unavailable; automatic package installation disabled."
    Write-Host "Download from: https://github.com/microsoft/winget-cli/releases" -ForegroundColor Gray
    $SkipInstall = $true
}

if (-not $ConfigureOnly) {
    # Check and install dependencies
    Write-Host ""
    Write-Status "Checking and Installing Dependencies" "Cyan"
    Write-Host "=====================================" -ForegroundColor Cyan
    Write-Host ""
    
    # Check CMake
    if (-not (Check-And-Install-CMake)) {
        $script:CMakeMissing = $true
        Write-Warning-Status "CMake unavailable; resolving dependent features below."
    }
    
    # Check NASM
    if ($Simd -ne "OFF" -and -not (Check-And-Install-NASM)) {
        $script:NASMMissing = $true
        Write-Warning-Status "NASM unavailable; resolving JPEG SIMD below."
    }
    
    # Check Python
    if ($Node -ne "OFF" -and -not (Check-And-Install-Python)) {
        $script:NodePythonMissing = $true
        Write-Warning-Status "Python unavailable; resolving Node feature below."
    }
    
    # Check Visual Studio Build Tools with ClangCL
        if (-not (Check-And-Install-VisualStudio)) {
        $script:CompilerMissing = $true
        Write-Warning-Status "Visual Studio unavailable; resolving dependent features below."
    }
    
    # Check Windows SDK
    if (-not (Check-WindowsSDK)) {
            if (-not (Install-WindowsSDK)) {
            $script:SdkMissing = $true
            Write-Warning-Status "Windows SDK unavailable; resolving dependent features below."
        }
    }
}
elseif ($Node -ne "OFF" -and -not (Check-And-Install-Python)) {
    $script:NodePythonMissing = $true
}

Write-Host ""
Write-Status "Configuring PDG Project and Dependencies" "Cyan"
Write-Host "=========================================" -ForegroundColor Cyan
Write-Host ""

if ([string]::IsNullOrEmpty($CMAKE_PATH) -and (Test-Command "cmake")) {
    $CMAKE_PATH = "cmake"
}
if (-not $CMAKE_PATH) { $script:CMakeMissing = $true }

. (Join-Path $PSScriptRoot "tools\configure-features.ps1")
Initialize-PDGFeatures
if ($pdgFeatures.Node.Enabled) {
$nodeOutLink = Join-Path $PSScriptRoot "deps\node\out"
New-Item -ItemType Directory -Path $pdgNodeOutDir -Force | Out-Null
if (Test-Path $nodeOutLink) {
    $nodeOutItem = Get-Item $nodeOutLink -Force
    if (($nodeOutItem.Attributes -band [IO.FileAttributes]::ReparsePoint) -ne 0) {
        Remove-DirectoryJunction -Path $nodeOutLink
    }
    else {
        $legacyNodeOut = Join-Path $PSScriptRoot ("$pdgBuildRoot\node-legacy-out-" + (Get-Date -Format "yyyyMMddHHmmss"))
        Write-Warning-Status "Preserving unscoped Node output at $legacyNodeOut"
        New-Item -ItemType Directory -Path (Split-Path $legacyNodeOut -Parent) -Force | Out-Null
        Move-Item $nodeOutLink $legacyNodeOut
    }
}
New-Item -ItemType Junction -Path $nodeOutLink -Target $pdgNodeOutDir | Out-Null
Write-Status "Node/V8 output: $pdgNodeOutDir" "Cyan"

}
$shouldBuildInterfaceTools = $pdgFeatures.BindingsGen.Enabled
$pdgCmakeInterfaceArgs = @("-DCAN_BUILD_INTERFACES=OFF")
if ($shouldBuildInterfaceTools) {
    $bcppExePath = Join-Path $PSScriptRoot "$pdgBuildRoot\bcpp\Release\bcpp.exe"
    if (-not (Test-Path $bcppExePath)) {
        $systemBcpp = Get-Command bcpp -ErrorAction SilentlyContinue
        if ($systemBcpp) { $bcppExePath = $systemBcpp.Source }
    }
    $pdgCmakeInterfaceArgs = @("-DCAN_BUILD_INTERFACES=ON", "-DBCPP_EXECUTABLE=$bcppExePath")
}
$pdgCmakeArgs = $pdgCmakeInterfaceArgs + @("-DCMAKE_CXX_STANDARD=20", "-DPDG_NODE_OUT_DIR=$pdgNodeOutDir")
$pdgCmakeArgs += "-DPDG_SOUND=$Sound"
$pdgCmakeArgs += "-DUSE_CHIPMUNK=$(ConvertTo-CMakeBool $pdgFeatures.Chipmunk.Enabled)"
$pdgCmakeArgs += "-DUSE_SPRITER=$(ConvertTo-CMakeBool $pdgFeatures.Spriter.Enabled)"
$pdgCmakeArgs += "-DPDG_USE_WEBTRANSPORT=$(ConvertTo-CMakeBool $pdgFeatures.WebTransport.Enabled)"
if ($pdgFeatures.WebTransport.Enabled) {
    foreach ($name in @('picoquic','picotls','mbedtls')) {
        $path = Join-Path $pdgFeatures.WebTransport.Cache ($name + $pdgFeatures.WebTransport.Suffix)
        $pdgCmakeArgs += "-DFETCHCONTENT_SOURCE_DIR_$($name.ToUpperInvariant())=$path"
    }
}
if ($Headless) {
    Write-Status "Headless mode enabled; configuring PDG with PDG_HEADLESS=ON." "Cyan"
    $pdgCmakeArgs += "-DPDG_HEADLESS=ON"
}

if ($pdgFeatures.Node.Enabled) {
# Configure main project using Visual Studio generator with ClangCL
try {
    Write-Status "Using Visual Studio generator (MSVC)" "Cyan"
        $vsGenerators = @("Visual Studio 17 2022", "Visual Studio 16 2019", "Visual Studio 15 2017")
        $configured = $false
        foreach ($vsGen in $vsGenerators) {
            try {
                Write-Status "Trying Visual Studio generator: $vsGen" "Cyan"
            Invoke-CMakeConfigure -SourcePath $PSScriptRoot -BuildPath $pdgMainBuildDir -Generator $vsGen -Arguments $pdgCmakeArgs
            Write-Success-Status "Successfully configured with Visual Studio generator"
                $configured = $true
                break
            }
            catch {
                Write-Warning-Status "Visual Studio generator $vsGen failed: $($_)"
                continue
            }
        }
        if (-not $configured) {
            throw "All Visual Studio generators failed"
    }
}
catch {
    Show-PDGFeatures
    Write-Error-Status "Main project configuration failed: $($_)"
    exit 1
}

Write-Host ""
}

Write-Status "Configuring Dependencies" "Cyan"
Write-Host "=======================" -ForegroundColor Cyan

# Configure GLFW
if ($Headless) {
    Write-Status "Skipping GLFW configuration for headless build." "Yellow"
}
else {
    Write-Status "Configuring GLFW Library..." "Yellow"
    try {
            $vsGen = "Visual Studio 17 2022"
        Invoke-CMakeConfigure -SourcePath (Join-Path $PSScriptRoot "deps\glfw") -BuildPath "$pdgBuildRoot\glfw" -Generator $vsGen -Arguments @("-DGLFW_BUILD_EXAMPLES=OFF", "-DGLFW_BUILD_TESTS=OFF", "-DUSE_MSVC_RUNTIME_LIBRARY_DLL=OFF")
    }
    catch {
        Disable-PDGFeature Glfw "GLFW configuration failed: $($_)"
        Disable-PDGFeature Graphics "GLFW configuration failed: $($_)"
    }
}

if ($pdgFeatures.Chipmunk.Enabled) {
# Configure Chipmunk
Write-Status "Configuring Chipmunk Library..." "Yellow"
try {
        $vsGen = "Visual Studio 17 2022"
    Invoke-CMakeConfigure -SourcePath (Join-Path $PSScriptRoot "deps\chipmunk") -BuildPath "$pdgBuildRoot\chipmunk" -Generator $vsGen -Arguments @("-DBUILD_DEMOS=OFF", "-DBUILD_SHARED=OFF", '-DCMAKE_MSVC_RUNTIME_LIBRARY=MultiThreaded$<$<CONFIG:Debug>:Debug>')
}
catch {
    Disable-PDGFeature Chipmunk "Chipmunk configuration failed: $($_)"
}

}

if ($pdgFeatures.Node.Enabled) {
# Configure PNG
Write-Status "Configuring PNG Library..." "Yellow"
$pngConfigCopied = Copy-File-If-Exists "deps\png\scripts\pnglibconf.h.prebuilt" "deps\png\pnglibconf.h"
if (-not $pngConfigCopied) {
    Write-Warning-Status "PNG library may not configure properly without pnglibconf.h"
}

# Configure JPEG Turbo
Write-Status "Configuring JPEG Turbo Library..." "Yellow"
$jpegConfigCopied = Copy-File-If-Exists "src\sys\libjpeg-turbo\jconfig-win32.h" "deps\libjpeg-turbo\src\jconfig.h"
if (-not $jpegConfigCopied) {
    Write-Warning-Status "libjpeg-turbo may not configure properly without jconfig.h"
}

try {
        $vsGen = "Visual Studio 17 2022"
    $jpegArguments = @("-DWITH_SIMD=$(ConvertTo-CMakeBool $pdgFeatures.Simd.Enabled)")
    if ($NASM_PATH) {
        $jpegArguments += "-DCMAKE_ASM_NASM_COMPILER=$NASM_PATH"
    }
    Invoke-CMakeConfigure -SourcePath (Join-Path $PSScriptRoot "deps\libjpeg-turbo") -BuildPath "$pdgBuildRoot\libjpeg-turbo" -Generator $vsGen -Arguments $jpegArguments
}
catch {
    Write-Error-Status "libjpeg-turbo configuration failed: $($_)"
    exit 1
}

}

if ($pdgFeatures.Node.Enabled) {
# Configure Node.js
Write-Status "Configuring Node.js Library..." "Yellow"
foreach ($rustTool in @("rustc", "cargo")) {
    $rustCommand = Get-Command $rustTool -ErrorAction SilentlyContinue
    if (-not $rustCommand) {
        Write-Error-Status "Node.js Temporal requires Rust and Cargo 1.86+. Install https://rustup.rs/ and restart this shell."
        exit 1
    }
    $rustVersion = [regex]::Match((& $rustCommand.Source --version | Out-String), '\d+\.\d+\.\d+')
    if (-not $rustVersion.Success -or [version]$rustVersion.Value -lt [version]'1.86.0') {
        Write-Error-Status "$rustTool 1.86 or newer is required for Node.js Temporal."
        exit 1
    }
}
if (Test-Path "deps\node\vcbuild.bat") {
    try {
        Push-Location "deps\node"
        
        # Set up Python environment for Node.js build
        if ($PYTHON_PATH -and $PYTHON_PATH -ne "python" -and $PYTHON_PATH -ne "python3" -and $PYTHON_PATH -ne "py") {
            # Add Python directory to PATH for this process
            $pythonDir = Split-Path $PYTHON_PATH -Parent
            $nodePythonPath = $pythonDir
            $pythonPathLink = Join-Path $PSScriptRoot "$pdgBuildRoot\python-path"
            if (Test-Path $pythonPathLink) {
                $pythonPathItem = Get-Item $pythonPathLink -Force
                if (($pythonPathItem.Attributes -band [IO.FileAttributes]::ReparsePoint) -ne 0) {
                    Remove-DirectoryJunction -Path $pythonPathLink
                }
                else {
                    Write-Warning-Status "Cannot replace non-junction Python path helper at $pythonPathLink"
                }
            }
            if (-not (Test-Path $pythonPathLink)) {
                New-Item -ItemType Junction -Path $pythonPathLink -Target $pythonDir | Out-Null
                $nodePythonPath = $pythonPathLink
            }
            $env:PATH = "$nodePythonPath;$pythonDir;$env:PATH"
            $env:PYTHON = $PYTHON_PATH
            Write-Status "Added Python directory to PATH: $nodePythonPath" "Cyan"
        }
        
        # Create output directories
        if (-not (Test-Path "out\Debug")) { New-Item -ItemType Directory -Path "out\Debug" -Force | Out-Null }
        if (-not (Test-Path "out\Release")) { New-Item -ItemType Directory -Path "out\Release" -Force | Out-Null }
        
        # Set Windows SDK version for Node.js build
        # Try to find the latest available Windows SDK version that includes what we need to build Node.js v26
        $latestSdkVersion = $null
        $sdkVersions = @(Get-InstalledWindowsSDKs | ForEach-Object { $_.Name })
        foreach ($version in $sdkVersions) {
            $sdkPath = "C:\Program Files (x86)\Windows Kits\10\Lib\$version"
            if (Test-Path $sdkPath) {
                $latestSdkVersion = $version
                Write-Status "Using Windows SDK version: $latestSdkVersion" "Green"
                break
            }
        }
        
        if ($latestSdkVersion) {
            $env:WindowsTargetPlatformVersion = $latestSdkVersion
            Write-Status "Set WindowsTargetPlatformVersion to: $latestSdkVersion" "Cyan"
        } else {
            Write-Warning-Status "Could not find a suitable Windows SDK version, using default"
        }
        
        # Run vcbuild with proper environment (using openssl-no-asm to avoid NASM requirement)
        Write-Status "Running Node.js vcbuild.bat..." "Cyan"
        $process = Start-Process -FilePath "cmd" -ArgumentList @("/c", "vcbuild.bat", "nobuild", "v8temporal") -Wait -PassThru -NoNewWindow
        
        if ($process.ExitCode -ne 0) {
            throw "Node.js configuration failed with exit code $($process.ExitCode)"
        }
        
        Write-Success-Status "Node.js configuration completed"
    }
    catch {
        Write-Error-Status "Node.js configuration failed: $($_)"
        Disable-PDGFeature Node "Node.js configuration failed: $($_)"
    }
    finally {
        Pop-Location
    }
}
else {
    Write-Error-Status "Node.js vcbuild.bat not found"
    Write-Error-Status "Node.js configuration is required. Exiting."
    exit 1
}

}

# Dependency configuration may have disabled AUTO features after the first pass.
$resolvedArgs = $pdgCmakeArgs + @("-DUSE_CHIPMUNK=$(ConvertTo-CMakeBool $pdgFeatures.Chipmunk.Enabled)", "-DPDG_HEADLESS=$(ConvertTo-CMakeBool (-not $pdgFeatures.Graphics.Enabled))")
try { if ($pdgFeatures.Node.Enabled) { Invoke-CMakeConfigure -SourcePath $PSScriptRoot -BuildPath $pdgMainBuildDir -Generator $vsGen -Arguments $resolvedArgs } }
catch { $script:PDGConfigFailed = $true; Write-Error-Status "Final configuration failed: $_" }
Save-PDGFeatures
Show-PDGFeatures
if ($script:PDGConfigFailed) { exit 1 }
Remove-Item (Join-Path $PSScriptRoot '.pdg-config-failed') -Force -ErrorAction SilentlyContinue

# Install the generated Windows build entry points.
if (Test-Path "tools\make_ps1") {
    Copy-Item "tools\make_ps1" "make.ps1" -Force
    if (Test-Path "tools\make_bat") {
        Copy-Item "tools\make_bat" "make.bat" -Force
    }
    Write-Host ""
    Write-Success-Status "Configuration completed successfully!"
    Write-Host "Type '.\make' to build the project." -ForegroundColor Yellow
}
else {
    Write-Host ""
    Write-Success-Status "Configuration completed successfully!"
    Write-Host "Use your preferred build system to compile the project." -ForegroundColor Yellow
}

Write-Host ""
Write-Status "Build Summary:" "Cyan"
Write-Host "- Main project: $pdgMainBuildDir\ directory" -ForegroundColor White
if ($Headless) {
    Write-Host "- Mode: headless (PDG_HEADLESS=ON)" -ForegroundColor White
    Write-Host "- GLFW: skipped for headless build" -ForegroundColor White
}
else {
    Write-Host "- GLFW: $pdgBuildRoot\glfw\ directory" -ForegroundColor White
}
Write-Host "- Chipmunk: $pdgBuildRoot\chipmunk\ directory" -ForegroundColor White
Write-Host "- libjpeg-turbo: $pdgBuildRoot\libjpeg-turbo\ directory" -ForegroundColor White
Write-Host "- Node.js: $pdgNodeOutDir\ directory" -ForegroundColor White
if ($shouldBuildInterfaceTools -and (Test-Path (Join-Path $PSScriptRoot "$pdgBuildRoot\bcpp\Release\bcpp.exe"))) {
    Write-Host "- bcpp (binding generator): $pdgBuildRoot\bcpp\Release\bcpp.exe" -ForegroundColor White
}

Write-Host ""
Write-Status "Dependency Installation and Configuration script finished." "Green"
