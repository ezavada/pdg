#!/bin/bash
# Shared feature selection for the POSIX configure frontend (Bash 3 compatible).
PDG_FEATURES='sound graphics node ios chipmunk spriter bindings-gen docs-gen bcpp glfw jsc pure-js webtransport xcode'
PDG_CONFIG_FAILED=no
pdg_key() { echo "$1" | tr 'a-z-' 'A-Z_'; }
pdg_bool() { [ "$1" = yes ] && echo ON || echo OFF; }
pdg_parse_features() {
    PDG_LEGACY_ARGS=()
    PDG_SKIP_INSTALL=no
    for feature in $PDG_FEATURES; do eval "PDG_$(pdg_key "$feature")_MODE=auto"; done
    for arg in "$@"; do
        case "$arg" in
            --skip-install) PDG_SKIP_INSTALL=yes; continue ;;
            --headless) arg=--graphics=off ;;
            --with-native-window) [ "$PLATFORM" = darwin ] && PDG_GLFW_MODE=off; PDG_LEGACY_ARGS+=("$arg"); continue ;;
            --enable-interface-tools) PDG_BCPP_MODE=on; arg=--bindings-gen=on ;;
            --pure-js) arg=--pure-js=on ;;
        esac
        feature=${arg%%=*}; feature=${feature#--}
        case " $PDG_FEATURES " in
            *" $feature "*)
                mode=${arg#*=}
                case "$mode" in auto|on|off) ;; *) echo "Expected --$feature=auto|on|off"; exit 1 ;; esac
                eval "PDG_$(pdg_key "$feature")_MODE=$mode"
                ;;
            *) PDG_LEGACY_ARGS+=("$arg") ;;
        esac
    done
}
pdg_feature_failed() {
    local feature=$1 key mode
    key=$(pdg_key "$feature")
    eval "mode=\$PDG_${key}_MODE"
    eval "PDG_${key}_ENABLED=no"
    printf -v "PDG_${key}_REASON" '%s' "$2"
    [ "$mode" = on ] && PDG_CONFIG_FAILED=yes
    return 0
}
# Only execute fixed installation recipes, after an explicit affirmative reply.
pdg_dependency() {
    local feature=$1 probe=$2 url=$3 recipe=$4 answer reason="required dependency missing"
    eval "$probe" && return 0
    printf -v "PDG_$(pdg_key "$feature")_URL" '%s' "$url"
    printf -v "PDG_$(pdg_key "$feature")_INSTALL" '%s' "$recipe"
    echo "-- $feature: missing dependency. $url"
    echo "   Manual installation: $recipe"
    if [ "$PDG_SKIP_INSTALL" != yes ] && [ -t 0 ] && [ -n "$recipe" ]; then
        read -r -p "Run '$recipe' to install dependencies for $feature? [y/N] " answer
        case "$answer" in
            y|Y|yes|YES)
                if eval "$recipe" && eval "$probe"; then return 0; fi
                reason='required dependency missing (installation failed)'
                ;;
            *) reason='required dependency missing (installation declined)' ;;
        esac
    fi
    pdg_feature_failed "$feature" "$reason"
    return 1
}
pdg_required_tool() {
    local features=$1 probe=$2 url=$3 recipe=$4 feature key enabled needed=no
    for feature in $features; do
        if [ "$feature" = bcpp ] && { command -v bcpp >/dev/null || [ -x "$PDG_ROOT/build/$BUILD_SUBDIR/bcpp/bcpp" ]; }; then continue; fi
        key=$(pdg_key "$feature"); eval "enabled=\$PDG_${key}_ENABLED"
        [ "$enabled" = yes ] && needed=yes
    done
    [ "$needed" = yes ] || return 0
    PDG_TOOL_MODE=auto; PDG_TOOL_ENABLED=yes
    if ! pdg_dependency tool "$probe" "$url" "$recipe"; then
        for feature in $features; do
            if [ "$feature" = bcpp ] && { command -v bcpp >/dev/null || [ -x "$PDG_ROOT/build/$BUILD_SUBDIR/bcpp/bcpp" ]; }; then continue; fi
            key=$(pdg_key "$feature"); eval "enabled=\$PDG_${key}_ENABLED"
            if [ "$enabled" = yes ]; then
                printf -v "PDG_${key}_URL" '%s' "$url"
                printf -v "PDG_${key}_INSTALL" '%s' "$recipe"
                pdg_feature_failed "$feature" "${PDG_TOOL_REASON} ($probe)"
            fi
        done
    fi
    return 0
}
pdg_resolve_features() {
    local feature key mode packages recipe
    for feature in $PDG_FEATURES; do
        key=$(pdg_key "$feature"); eval "mode=\$PDG_${key}_MODE"
        eval "PDG_${key}_ENABLED=yes"
        case "$feature" in
            sound) url='https://ffmpeg.org/download.html' ;;
            graphics|glfw) url='https://www.glfw.org/docs/latest/compile.html' ;;
            node) url='https://nodejs.org/en/download' ;;
            ios|jsc|xcode) url='https://developer.apple.com/xcode/' ;;
            chipmunk) url='https://chipmunk-physics.net/' ;;
            spriter) url='https://github.com/lucidspriter/SpriterPlusPlus' ;;
            bcpp|bindings-gen) url='https://invisible-island.net/bcpp/' ;;
            docs-gen) url='https://www.doxygen.nl/download.html' ;;
            pure-js) url='https://emscripten.org/docs/getting_started/downloads.html' ;;
            webtransport) url='https://github.com/private-octopus/picoquic' ;;
        esac
        printf -v "PDG_${key}_URL" '%s' "$url"
        if [ "$mode" = off ]; then pdg_feature_failed "$feature" 'deliberately disabled by configure'; fi
        # Modern iOS targets link the SDK framework; the bundled engine is legacy.
        if [ "$PLATFORM" = darwin ] && [ "$feature" = jsc ] && [ "$mode" = auto ]; then
            pdg_feature_failed jsc 'iOS uses the SDK JavaScriptCore framework; bundled source build requires --jsc=on'
        fi
    done
    recipe='sudo apt-get install cmake'; [ "$PLATFORM" = darwin ] && recipe='brew install cmake'
    pdg_required_tool 'node graphics glfw chipmunk bcpp bindings-gen docs-gen ios jsc xcode' 'command -v cmake >/dev/null' 'https://cmake.org/download/' "$recipe"
    recipe='sudo apt-get install build-essential'; [ "$PLATFORM" = darwin ] && recipe='xcode-select --install'
    pdg_required_tool 'node graphics glfw chipmunk bcpp bindings-gen ios jsc' 'command -v c++ >/dev/null && command -v make >/dev/null' 'https://gcc.gnu.org/install/' "$recipe"
    if [ "$PDG_NODE_ENABLED" = yes ]; then
        recipe='sudo apt-get install python3'; [ "$PLATFORM" = darwin ] && recipe='brew install python@3.13'
        pdg_dependency node 'NODE_PYTHON_PATH=$(find_node_python)' 'https://www.python.org/downloads/' "$recipe" || true
        pdg_dependency node 'command -v rustc >/dev/null && command -v cargo >/dev/null' 'https://rustup.rs/' '' || true
        pdg_dependency node 'test -f "$PDG_ROOT/deps/node/src/node_version.h"' 'https://nodejs.org/en/download' 'git submodule update --init deps/node' || true
        if [ "$PLATFORM" = linux ]; then
            pdg_dependency node 'pkg-config --exists libjpeg openssl zlib' 'https://github.com/ezavada/pdg#building-from-source' 'sudo apt-get install pkg-config libjpeg-dev libssl-dev zlib1g-dev' || true
        fi
        if [ "$USE_SYSTEM_NODE" = yes ]; then
            recipe='sudo apt-get install nodejs npm'; [ "$PLATFORM" = darwin ] && recipe='brew install node'
            pdg_dependency node 'command -v node >/dev/null && command -v npm >/dev/null' 'https://nodejs.org/en/download' "$recipe" || true
        fi
    fi
    if [ "$PDG_SPRITER_ENABLED" = yes ]; then
        pdg_dependency spriter 'test -f "$PDG_ROOT/deps/SpriterPlusPlus/spriterengine/spriterengine.h"' 'https://github.com/lucidspriter/SpriterPlusPlus' 'git submodule update --init deps/SpriterPlusPlus' || true
    fi
    if [ "$PDG_CHIPMUNK_ENABLED" = yes ]; then
        pdg_dependency chipmunk 'test -f "$PDG_ROOT/deps/chipmunk/CMakeLists.txt"' 'https://chipmunk-physics.net/' '' || true
    fi
    if [ "$PDG_GRAPHICS_ENABLED" = yes ] && [ "$PLATFORM" = linux ]; then
        pdg_dependency graphics 'pkg-config --exists gl glu freetype2 fontconfig x11 xrandr xinerama xcursor xi' 'https://www.glfw.org/docs/latest/compile.html' 'sudo apt-get install libgl-dev libglu1-mesa-dev libfreetype-dev libfontconfig-dev libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev' || true
    fi
    if [ "$PDG_SOUND_ENABLED" = yes ]; then
        if [ "$PDG_SOUND_MODE" = auto ] && [ "$PDG_GRAPHICS_ENABLED" = no ]; then
            pdg_feature_failed sound 'AUTO sound disabled for headless build'
        elif [ "$PLATFORM" = linux ]; then
            pdg_dependency sound 'pkg-config --exists openal "libavformat >= 59" "libavcodec >= 59" "libavutil >= 57" "libswresample >= 4"' 'https://ffmpeg.org/download.html' 'sudo apt-get install libopenal-dev libavformat-dev libavcodec-dev libavutil-dev libswresample-dev pkg-config' || true
        elif [ "$PDG_SOUND_MODE" = auto ] && [ "$PDG_GRAPHICS_ENABLED" = no ]; then
            pdg_feature_failed sound 'AUTO sound disabled for headless build'
        fi
    fi
    for feature in ios jsc xcode; do
        eval "mode=\$PDG_$(pdg_key "$feature")_ENABLED"
        if [ "$mode" = yes ]; then
            if [ "$PLATFORM" != darwin ]; then pdg_feature_failed "$feature" 'requires macOS and Xcode';
            else pdg_dependency "$feature" 'xcodebuild -version >/dev/null 2>&1 && xcrun --sdk iphoneos --show-sdk-path >/dev/null 2>&1' 'https://developer.apple.com/xcode/' '' || true; fi
        fi
    done
    if [ "$PDG_PURE_JS_ENABLED" = yes ]; then
        recipe='sudo apt-get install emscripten'; [ "$PLATFORM" = darwin ] && recipe='brew install emscripten'
        pdg_dependency pure-js 'command -v em++ >/dev/null && command -v emmake >/dev/null' 'https://emscripten.org/docs/getting_started/downloads.html' "$recipe" || true
    fi
    BCPP_PATH=$(command -v bcpp || true)
    [ -x "$PDG_ROOT/build/$BUILD_SUBDIR/bcpp/bcpp" ] && BCPP_PATH="$PDG_ROOT/build/$BUILD_SUBDIR/bcpp/bcpp"
    if [ "$PDG_BCPP_ENABLED" = yes ] && [ -z "$BCPP_PATH" ]; then
        pdg_dependency bcpp 'test -f "$PDG_ROOT/tools/bcpp.tar.zip" && command -v c++ >/dev/null' 'https://invisible-island.net/bcpp/' '' || true
        BCPP_PATH="$PDG_ROOT/build/$BUILD_SUBDIR/bcpp/bcpp"
    fi
    if [ "$PDG_BINDINGS_GEN_ENABLED" = yes ]; then
        [ "$PDG_NODE_ENABLED" = yes ] || pdg_feature_failed bindings-gen 'native Node configuration unavailable; add --node=on' 
        [ "$PDG_BCPP_ENABLED" = yes ] || pdg_feature_failed bindings-gen 'bcpp disabled or unavailable; add --bcpp=on'
        [ -n "$NODE_PYTHON_PATH" ] || pdg_feature_failed bindings-gen 'Python interpreter unavailable'
    fi
    if [ "$PDG_DOCS_GEN_ENABLED" = yes ]; then
        recipe='sudo apt-get install doxygen graphviz nodejs npm'; [ "$PLATFORM" = darwin ] && recipe='brew install doxygen graphviz node'
        pdg_dependency docs-gen 'command -v doxygen >/dev/null && command -v dot >/dev/null && command -v node >/dev/null && command -v npm >/dev/null' 'https://www.doxygen.nl/download.html' "$recipe" || true
    fi
    if [ "$PDG_GLFW_ENABLED" = yes ]; then
        pdg_dependency glfw 'test -f "$PDG_ROOT/deps/glfw/CMakeLists.txt"' 'https://www.glfw.org/download.html' '' || true
        [ "$PDG_GRAPHICS_ENABLED" = yes ] || pdg_feature_failed glfw 'graphics disabled; add --graphics=on'
    fi
    PDG_WEBTRANSPORT_CACHE="${PDG_WEBTRANSPORT_SOURCES:-$PDG_ROOT/build/webtransport/sources}"
    if [ "$PDG_WEBTRANSPORT_ENABLED" = yes ]; then
        if [ -f "$PDG_ROOT/build/webtransport/desktop-$BUILD_SUBDIR/_deps/picoquic-src/picoquic/picoquic.h" ]; then
            PDG_WEBTRANSPORT_CACHE="$PDG_ROOT/build/webtransport/desktop-$BUILD_SUBDIR/_deps"
            PDG_WEBTRANSPORT_CACHE_SUFFIX=-src
        else
            pdg_dependency webtransport 'test -f "$PDG_WEBTRANSPORT_CACHE/picoquic/picoquic/picoquic.h" && test -f "$PDG_WEBTRANSPORT_CACHE/mbedtls/include/mbedtls/ssl.h" && test -f "$PDG_WEBTRANSPORT_CACHE/picotls/include/picotls.h"' 'https://github.com/private-octopus/picoquic' 'PDG_WEBTRANSPORT_DESTINATION="$PDG_WEBTRANSPORT_CACHE" node "$PDG_ROOT/tools/node-pdg/prepare-webtransport.js"' || true
        fi
        if [ "$PDG_WEBTRANSPORT_ENABLED" = yes ]; then
            for feature in picoquic picotls mbedtls; do
                PDG_CMAKE_OPTIONS="-DFETCHCONTENT_SOURCE_DIR_$(pdg_key "$feature")=$PDG_WEBTRANSPORT_CACHE/$feature${PDG_WEBTRANSPORT_CACHE_SUFFIX:-} $PDG_CMAKE_OPTIONS"
            done
        fi
    fi
    if [ "$PLATFORM" != darwin ] && [ "$PDG_GRAPHICS_ENABLED" = yes ] && [ "$PDG_GLFW_ENABLED" = no ]; then
        pdg_feature_failed graphics 'GLFW disabled or unavailable; add --glfw=on'
    fi
    HEADLESS_BUILD=no; [ "$PDG_GRAPHICS_ENABLED" = no ] && HEADLESS_BUILD=yes
    if [ "$HEADLESS_BUILD" = yes ] && [ "$PDG_SOUND_MODE" = auto ] && [ "$PDG_SOUND_ENABLED" = yes ]; then
        pdg_feature_failed sound 'AUTO sound disabled for headless build'
    fi
    [ "$HEADLESS_BUILD" = yes ] && PDG_CMAKE_OPTIONS="-DPDG_HEADLESS=ON $PDG_CMAKE_OPTIONS"
    [ "$PDG_GLFW_ENABLED" = no ] && USE_GLFW=no
    if [ "$USE_GLFW" = no ]; then
        GLFW_TARG=''
        [ "$PLATFORM" = darwin ] && PDG_CMAKE_OPTIONS="$PDG_CMAKE_OPTIONS -DUSE_GLFW_MAC=OFF"
    fi
    BUILD_IOS=$PDG_IOS_ENABLED; USE_JAVASCRIPTCORE=$PDG_IOS_ENABLED; BUILD_JAVASCRIPTCORE=$PDG_JSC_ENABLED
    BUILD_EMSCRIPTEN=$PDG_PURE_JS_ENABLED
    PDG_NODE_TARG=''; [ "$PDG_NODE_ENABLED" = yes ] && PDG_NODE_TARG=node
    PDG_CHIPMUNK_TARG=''; [ "$PDG_CHIPMUNK_ENABLED" = yes ] && PDG_CHIPMUNK_TARG=chipmunk
    ENABLE_INTERFACE_TOOLS=$PDG_BINDINGS_GEN_ENABLED
    PDG_CMAKE_OPTIONS="-DPDG_USE_WEBTRANSPORT=$(pdg_bool "$PDG_WEBTRANSPORT_ENABLED") -DUSE_CHIPMUNK=$(pdg_bool "$PDG_CHIPMUNK_ENABLED") -DUSE_SPRITER=$(pdg_bool "$PDG_SPRITER_ENABLED") -DPDG_SOUND=$(pdg_bool "$PDG_SOUND_ENABLED") $PDG_CMAKE_OPTIONS"
    # Avoid publishing a usable-looking configuration when ON requirements failed.
    if [ "$PDG_CONFIG_FAILED" = yes ]; then pdg_report; pdg_write_failed_makefile; exit 1; fi
}
pdg_report() {
    local feature key enabled reason url install
    echo 'Excluded features:'
    echo 'Dependency reference: https://github.com/ezavada/pdg#building-from-source'
    local report_features="$PDG_FEATURES"
    [ "${PDG_CMAKE_ENABLED:-yes}" = no ] && report_features="$report_features cmake"
    [ "${PDG_COMPILER_ENABLED:-yes}" = no ] && report_features="$report_features compiler"
    for feature in $report_features; do
        key=$(pdg_key "$feature"); eval "enabled=\$PDG_${key}_ENABLED; reason=\${PDG_${key}_REASON:-}; url=\${PDG_${key}_URL:-}; install=\${PDG_${key}_INSTALL:-}"
        if [ "$enabled" = no ]; then
            echo "  $feature: no${reason:+ — $reason}"
            echo "    Enable: ./configure --$feature=on"
            [ -z "$url" ] || echo "    Dependencies: $url"
            [ -z "$install" ] || echo "    Install: $install"
        fi
    done
}
pdg_write_failed_makefile() {
    echo '# Configuration failed. Reconfigure before building.' > Makefile
    echo 'all: pdg' >> Makefile
    pdg_report > .pdg-config-failed
    for target in pdg pdg-libs pdg-tests pdg-node node docs js-interfaces chipmunk glfw pdg-ios pdg-js jsc bcpp; do
        printf '%s:\n\t@cat .pdg-config-failed\n\t@echo "Configuration failed; rerun ./configure and resolve the reported dependencies."\n\t@false\n' "$target" >> Makefile
    done
}
pdg_finalize_makefile() {
    # Rewrite unavailable targets and prerequisites without overriding make recipes.
    export PDG_FEATURES PDG_CONFIG_FAILED
    for feature in $PDG_FEATURES; do
        key=$(pdg_key "$feature")
        export "PDG_${key}_ENABLED" "PDG_${key}_REASON" "PDG_${key}_URL" "PDG_${key}_INSTALL"
    done
    "${NODE_PYTHON_PATH:-python3}" "$PDG_ROOT/tools/configure-makefile.py"
}
