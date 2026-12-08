# Clean release consumers

The `Clean consumers` workflow checks Windows x86_64 and Linux x86_64/arm64.
Each job uses a fresh hosted VM and checkout. The inputs identify the successful
Release runs whose uploaded ZIPs should be tested; this workflow never publishes.
It also runs when its harness or SDK inputs change on `pdg-1.3`, using the
recorded successful Release runs as package inputs.
Manual `sdk_runner` selection reruns one SDK/npm source job while retaining
earlier package-runtime results. Linux setup preserves Ubuntu's repository
signatures and replaces regional EC2 mirrors with the primary Ubuntu archive.

SDK jobs build a separate C++20 CMake application against `pdg-lib`. Only the
third-party Node compiler dependency cache is reused; PDG and the application
are built from the new checkout. The npm source pack is installed in another
project with ordinary Node 26, official downloaded headers and its own npm cache.
No development addon, `npm_config_nodedir` or checkout module search path is used.
The installed declarations compile a real TypeScript application before execution.

Runtime jobs verify checksums and freshly extract both Release and Debug ZIPs.
They compile an independent native TypeScript application and import the packaged
MVC implementation. Windows runs with only System32 in PATH and checks loaded
DLLs against Windows and package directories. This is a fresh hosted Windows VM,
not a minimal Windows installation; the DLL checks guard against toolchain paths.
Linux runs in fresh Ubuntu 24.04 containers with only the documented runtime
libraries plus Xvfb/Mesa. The image has no Node, npm, C++ compiler or CMake, no
checkout mount, and execution has no network. Audio uses OpenAL's silent backend.

The entry points are `node test/release-consumers/check.js <mode> <work> [assets]`.
Work directories must be outside the checkout. Modes are `cpp`, `node`,
`native-prepare`, `native-windows`, and `native-linux`. Configure the source
checkout before the `cpp`/`node` modes. Native preparation needs ordinary Node/npm,
CMake for ZIP extraction, and the ZIP/checksum artifact directory. Linux execution
needs Docker. Consumers and evidence remain in the work directory for inspection.
