# Linux binary runtime

The release binaries target Ubuntu 24.04 on the architecture in the ZIP filename.
They use the system OpenAL and FFmpeg shared libraries. These libraries are not
included in the ZIP; their Ubuntu packages supply their dependencies and notices.
Other distributions need compatible library ABIs. Ubuntu 22.04's standard FFmpeg
packages do not provide the required ABI.

Install the runtime packages on Ubuntu 24.04:

```sh
sudo apt update
sudo apt install libopengl0 libglu1-mesa libfreetype6 libfontconfig1 \
    libjpeg-turbo8 libopenal1 libavformat60 libavcodec60 libavutil58 \
    libswresample4 libstdc++6 libatomic1 libx11-6 libxcursor1 libxi6 libxinerama1 \
    libxrandr2 libwayland-client0 libwayland-cursor0 libwayland-egl1 libxkbcommon0 \
    fonts-dejavu-core
```

Extract the ZIP, then run a script from a graphical desktop session:

```sh
./pdg /absolute/path/to/game.js
# The Debug archive names its executable pdg-debug.
```

Use `ldd ./pdg` to diagnose missing shared libraries. A functioning OpenGL driver
and an audio device are needed for graphical playback. Automated containers can
install `xvfb libgl1-mesa-dri`, run `xvfb-run -a ./pdg /path/to/check.js`, and set
`ALSOFT_DRIVERS=null` for silent audio validation. This does not test speakers or
headphones.

The archive includes native JavaScript API declarations under `types` and the
separate MVC package under `mvc-app`. See `TYPESCRIPT.md` for usage. Bundled code notices are in
`THIRD_PARTY_LICENSES`; the engine license is `LICENSE`.
