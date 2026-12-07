# Native Node build cache

The Linux (x86_64 and arm64), macOS, Windows and Emscripten release jobs use this composite
action after toolchain/dependency installation and WebTransport source preparation.
It restores Node before native configuration, runs the existing Node build helper
even on a cache hit, verifies the artifacts, then saves immediately. Later PDG
build, test or packaging failures do not discard a successful Node build.

The exact cache key includes the Node submodule commit and version header, runner
image label, OS/CPU, checkout path, compiler/SDK and Rust/Cargo versions, relevant
environment flags and Node/configure helper contents. It intentionally excludes the release
tag, PDG version, engine sources and workflow run ID. There are no broad fallback
keys or cross-OS restores. Changing the cache format requires bumping `pdg-node-v2`
in `cache.js`; GitHub cache entries are immutable.

The cache contains the Release executable, version stamp and static libraries,
including libffi, LIEF, and the self-contained Rust `node_crates` archive for Temporal.
Linux also retains the object trees referenced by GNU thin archives. Darwin and
MSVC archives embed their objects; their duplicate intermediate trees are omitted.
The verification step checks core library sizes, the stamp, the executable's
version and Temporal initialization, and every thin archive member path. Only
a successful build and verification can reach the cache save step.

Configuration still runs on a hit to recreate the `deps/node/out` link/junction,
generated makefiles and tool paths. PDG Release and Debug both use Release Node
dependencies. The Emscripten job also builds a native PDG executable to host
the browser WebSocket/WebTransport tests; it uses the macOS Node cache and passes
that executable through `PDG_EXECUTABLE`. Documentation uses setup-node without
compiling native Node. The TypeScript job's npm cache is separate.
The browser job selects Homebrew's OpenSSL CLI for its native host's TLS test
certificates through `OPENSSL`.

POSIX CI builds use two compiler jobs to fit the V8 build within hosted-runner
memory. Local builds can set `PDG_NODE_BUILD_JOBS` to control parallelism.

A cold Windows build gets 180 minutes through `PDG_NODE_BUILD_TIMEOUT_MINUTES`.
The build helper retains its 60-minute default outside this action; explicit
overrides must be whole minutes between 1 and 300. The first uncached run must
finish Node successfully before there is anything to restore.

The Windows helper adds `Synchronization.lib` through a temporary `LINK` option
for Node's Rust/Temporal code and its `mksnapshot` host tool. It preserves caller
link options and restores the environment after the build. PDG's native Windows
target links the same SDK library explicitly; no Node submodule patch is needed.

[GitHub cache access is scoped to the current or default branch](https://docs.github.com/en/actions/reference/workflows-and-actions/dependency-caching#restrictions-for-accessing-a-cache).
For reuse across release tags, run manual Release validation on the default branch
after merging the candidate, with the intended version tag as its input. This
warms default-branch caches that tag runs can read. A cache created only on a
validation branch or one tag is not available to unrelated branches/tags. Manual
Release validation still does not publish. Hosted image/toolchain changes or
GitHub cache eviction can require another cold build.

Run `./test/tools node-build node-cache` for helper/cache regression checks. The
cache metadata/verification helper can also be invoked directly:

```sh
PDG_NODE_CACHE_RUNNER=macos-15 GITHUB_OUTPUT=/tmp/pdg-node-cache-output \
    node .github/actions/node-build/cache.js metadata
node .github/actions/node-build/cache.js verify
```
