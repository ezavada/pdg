#!/usr/bin/env bash
set -euo pipefail
mkdir -p /work/source /results
rsync -a --delete --exclude=.git --exclude=build --exclude=node_modules \
    --exclude=artifacts --exclude=docs --exclude=ios --exclude=.codex --exclude=.agents \
    --exclude=deps/node/out --exclude=deps/node/test --exclude=deps/node/tools \
    --exclude=deps/SpriterPlusPlus/build /input/ /work/source/
cd /work/source
arch=$(uname -m);case "$arch" in aarch64)arch=arm64;;x86_64);;*)exit 2;;esac
cmake -S deps/chipmunk -B "build/linux/$arch/chipmunk" -DBUILD_DEMOS=OFF -DINSTALL_DEMOS=OFF -DBUILD_SHARED=OFF -DBUILD_STATIC=ON
cmake --build "build/linux/$arch/chipmunk" -j "${PDG_JOBS:-6}"
for mode in ON OFF AUTO;do
    cmake -S . -B "/work/audio-$mode" -G Ninja -DPDG_HEADLESS=ON -DPDG_SOUND="$mode" \
        -DUSE_CHIPMUNK=ON -DUSE_SPRITER=ON -DBUILD_TESTING=ON \
        -DCAN_BUILD_INTERFACES=OFF -DCAN_BUILD_JSC_INTERFACES=OFF
    targets=(pdg-sound-pcm-tests);if [ "$mode" = ON ];then targets+=(pdg-lib-debug pdg-sound-output-tests pdg-sound-codec-tests);fi
    cmake --build "/work/audio-$mode" --target "${targets[@]}" -j "${PDG_JOBS:-6}"
    ctest --test-dir "/work/audio-$mode" --output-on-failure -R '^pdg-sound-(pcm|output)$' --output-junit "/results/audio-$mode.xml"
    if [ "$mode" = ON ];then
        mkdir -p /work/audio-codecs
        codecs=()
        for extension in wav mp3 flac aiff m4a ogg opus;do
            fixture="/work/audio-codecs/tone.$extension"
            ffmpeg -hide_banner -loglevel error -y -f lavfi -i 'sine=frequency=440:sample_rate=48000:duration=0.5' "$fixture"
            codecs+=("$fixture")
        done
        /work/audio-ON/src/pdg-sound-codec-tests "${codecs[@]}" | tee /results/codecs.log
    fi
done
