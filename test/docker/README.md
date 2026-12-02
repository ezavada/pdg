# Linux physics validation

Run `bash test/docker/physics` from a Docker-enabled host. It builds an Ubuntu
24.04 toolchain image and runs native C++ physics-owner, PhysicsBody and pose
tests, plus Spriter playback with Chipmunk. A second headless build disables both
Spriter and Chipmunk to check shared Basic-solver contracts and capability guards.

The checkout is mounted read-only. A named `pdg-physics-linux-build` volume holds
the isolated source copy and incremental Linux builds. Logs and JUnit results go
to `artifacts/test-results/linux-docker/`. `PDG_JOBS` defaults to 6.

This lane does not validate a Linux desktop, JavaScript runtime, or imported rigs
on the Basic solver. Animation physics requires Chipmunk by design.

`test/docker/audio` builds the independent Linux sound lane on the host Docker
architecture (including local arm64). It checks headless ON/OFF/AUTO selection,
bounded decoder/pitch processing, and OpenAL Soft loopback queue/pause/cursor/drain
behavior. The ON build includes FFmpeg for native-format decoding and compiles the
shared engine. Loopback requires no host sound device. Listening on a real Linux
GUI/audio device is a separate acceptance check.

The sound lane also generates its own WAV, MP3, FLAC, AIFF, AAC, Vorbis, and
Opus fixtures and checks incremental file/memory decoding, seeking, and selected
loops. Reports are written to `artifacts/test-results/linux-audio-docker/`.
Linux Node addons default to sound-free; `node-gyp configure -- -Dpdg_sound=1`
enables the same OpenAL/FFmpeg path when those development packages are installed.
