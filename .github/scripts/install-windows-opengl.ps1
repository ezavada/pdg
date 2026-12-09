# App-local software OpenGL for hosted tests; these DLLs are not release assets.
param([Parameter(Mandatory = $true)][string[]]$DestinationDirectory)
$ErrorActionPreference = 'Stop'
$version = '26.3.1'
$expectedHash = '64e84cf13d67dd354640bf443ed0445e6a83afd06a5729f0750b3744d633b3f1'
$temporary = if ($env:RUNNER_TEMP) { $env:RUNNER_TEMP } else { [IO.Path]::GetTempPath() }
$archive = Join-Path $temporary "pdg-mesa-$version-msvc.7z"
$unpacked = Join-Path $temporary "pdg-mesa-$version-msvc"
if (-not (Test-Path $archive) -or (Get-FileHash $archive -Algorithm SHA256).Hash -ne $expectedHash) {
    Invoke-WebRequest "https://github.com/pal1000/mesa-dist-win/releases/download/$version/mesa3d-$version-release-msvc.7z" -OutFile $archive
}
if ((Get-FileHash $archive -Algorithm SHA256).Hash -ne $expectedHash) { throw 'Mesa archive checksum mismatch' }
New-Item -ItemType Directory -Path $unpacked -Force | Out-Null
$sevenZip = Get-Command 7z.exe -ErrorAction SilentlyContinue
if ($sevenZip) {
    & $sevenZip.Source x $archive "-o$unpacked" -y | Write-Host
} else {
    & (Join-Path $env:SystemRoot 'System32/tar.exe') -xf $archive -C $unpacked
}
if ($LASTEXITCODE -ne 0) { throw 'Mesa extraction failed' }
$runtime = Join-Path $unpacked 'x64'
$libraries = @('opengl32.dll', 'libgallium_wgl.dll')
if (Test-Path (Join-Path $runtime 'libglapi.dll')) { $libraries += 'libglapi.dll' }
foreach ($library in $libraries) {
    if (-not (Test-Path (Join-Path $runtime $library))) { throw "Mesa runtime missing: $library" }
}
foreach ($destination in $DestinationDirectory) {
    New-Item -ItemType Directory -Path $destination -Force | Out-Null
    foreach ($library in $libraries) { Copy-Item (Join-Path $runtime $library) $destination -Force }
    Write-Host "Installed Mesa $version software OpenGL for tests in $destination"
}
$env:GALLIUM_DRIVER = 'llvmpipe'
$env:LIBGL_ALWAYS_SOFTWARE = '1'
if ($env:GITHUB_ENV) {
    'GALLIUM_DRIVER=llvmpipe', 'LIBGL_ALWAYS_SOFTWARE=1' | Out-File $env:GITHUB_ENV -Append -Encoding utf8
}
