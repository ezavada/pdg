# Vendored audio dependencies

Imported without source modifications on 2026-10-11. Headers and licenses are
kept at their upstream relative paths; include the repository `deps` directory.
No new git submodule is required.

| Library | Upstream | Pinned revision | License |
| --- | --- | --- | --- |
| Signalsmith Stretch | https://github.com/Signalsmith-Audio/signalsmith-stretch | a670068d9aeb64913331d5cc29337b19a457a7df | MIT, `signalsmith-stretch/LICENSE.txt` |
| Signalsmith Linear | https://github.com/Signalsmith-Audio/linear | 146b26f91b48835d665fa0498d64d9617818d27a | MIT, `signalsmith-linear/LICENSE.txt` |
| nlohmann/json (configuration JSON) | https://github.com/nlohmann/json | v3.11.3, single_include/nlohmann/json.hpp | MIT, `nlohmann/LICENSE.MIT` |
| dr_libs (WAV, MP3, FLAC) | https://github.com/mackron/dr_libs | dfe8377631000664666519fdb83da193fd8037f4 | MIT or public domain, `dr-libs/LICENSE` |

Stretch requires Linear; a single Stretch header is insufficient. Stretch's
upstream browser sources and release bundle are preserved under `web`; PDG build
integration must use the pinned source rather than fetching a moving release.
The optional upstream command-line utility/submodules are not used.

Decoder format support and streaming limits are reported by PDG's audio layer;
these dependencies do not by themselves establish backend runtime support.
