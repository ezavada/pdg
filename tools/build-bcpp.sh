#!/bin/bash
# Build on demand; clean preserves this cache, superclean removes build/.
set -e
root=$1
subdir=$2
build="$root/build/$subdir/bcpp"
[ ! -x "$build/bcpp" ] || exit 0
command -v bcpp >/dev/null && exit 0
source_root="$root/build/$subdir/bcpp-src"
mkdir -p "$source_root" "$build"
(cd "$source_root" && cmake -E tar xvf "$root/tools/bcpp.tar.zip" --format=zip >/dev/null && cmake -E tar xvf bcpp.tar >/dev/null)
cmake -S "$root/tools/bcpp" -B "$build" -DBCPP_SOURCE_DIR="$source_root/bcpp-20120318/code" -DCMAKE_BUILD_TYPE=Release
cmake --build "$build" --config Release
