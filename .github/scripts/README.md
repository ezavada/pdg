# Hosted Windows graphics

`install-windows-opengl.ps1` downloads the pinned Mesa MSVC release and verifies
its SHA-256 before extracting it. It installs app-local desktop OpenGL DLLs in
the supplied test executable directories and selects llvmpipe software rendering.
This lets the graphics/window tests execute on hosted runners without a suitable
hardware OpenGL driver. The test assertions are unchanged.

The Release workflow installs the renderer in the native Release/Debug build
directories and the `test/pdg-run.exe` directory. Packaging stages explicit
runtime files; a separate ZIP check verifies that the test renderer is excluded.
Normal local builds continue to use their installed graphics driver.

Manual Release runs accept `target` (`all` by default) so one platform can be
retested after a failure. Use `all` for final candidate acceptance. Manual runs
never publish; tag pushes still require every release job before publication.
