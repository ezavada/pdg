#!/bin/bash
# -------------------------------------------
# copy-node-module-source.sh
#
# copies all the source for the pdg Node.js module into a target location
#
# Written by Ed Zavada, 2012
# Copyright (c) 2012, Dream Rock Studios, LLC
#
# Permission is hereby granted, free of charge, to any person obtaining a
# copy of this software and associated documentation files (the
# "Software"), to deal in the Software without restriction, including
# without limitation the rights to use, copy, modify, merge, publish,
# distribute, sublicense, and/or sell copies of the Software, and to permit
# persons to whom the Software is furnished to do so, subject to the
# following conditions:
#
# The above copyright notice and this permission notice shall be included
# in all copies or substantial portions of the Software.
#
# THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
# OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
# MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN
# NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
# DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR
# OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE
# USE OR OTHER DEALINGS IN THE SOFTWARE.
#
# -------------------------------------------

# load pdgrc
_SD=`pwd`;while [ "`pwd`" != '/' ];do { if [ -e ".pdgrc" ];then { source .pdgrc;break; } fi;cd ..; } done;cd $_SD
if [ -z "$PDG_ROOT" ]; then
	echo "FATAL: couldn't source .pdgrc in `pwd` or it's parent directories. Have you run configure yet?"
	exit 1
fi

source "$PDG_ROOT/tools/submodules.sh"
if ! ensure_repo_submodule "$PDG_ROOT" "deps/node" "deps/node/src/node_version.h" "Node.js source checkout"; then
    exit 1
fi

if [ -z "$1" ]; then
    echo "USAGE: copy-node-module-source.sh target_dir"
    exit 1
fi

cd $PDG_ROOT
"$PDG_ROOT/tools/node" "$PDG_ROOT/tools/build-interface-metadata.js" || exit 1

"$PDG_ROOT/tools/node" "$PDG_ROOT/tools/bundle-websocket.js" || exit 1

TARGET_DIR=$1
mkdir -p $TARGET_DIR/deps/chipmunk/include
mkdir -p $TARGET_DIR/deps/glfw/include
mkdir -p $TARGET_DIR/deps/glfw/src
mkdir -p $TARGET_DIR/deps/glm/detail
mkdir -p $TARGET_DIR/deps/minizip
mkdir -p $TARGET_DIR/src
mkdir -p $TARGET_DIR/man

RSYNC="rsync -t"

echo -e "${HEAD}Collecting all the files for the module${BOLD_BLUE}"
# put everything into the package
echo " * src/bindings/common ==> $TARGET_DIR/src/bindings/common"
$RSYNC -r --delete --force src/bindings/common $TARGET_DIR/src/bindings/
echo " * src/bindings/javascript/v8 ==> $TARGET_DIR/src/bindings/javascript/v8"
$RSYNC -r --delete --force src/bindings/javascript/v8 $TARGET_DIR/src/bindings/javascript/
echo " * src/bindings/generated ==> $TARGET_DIR/src/bindings/generated"
$RSYNC -r --delete --force src/bindings/generated $TARGET_DIR/src/bindings/
echo " * src/bindings/javascript/memblock.* ==> $TARGET_DIR/src/bindings/javascript/"
$RSYNC src/bindings/javascript/memblock.* $TARGET_DIR/src/bindings/javascript/
echo " * src/bindings/node ==> $TARGET_DIR/src/bindings/node"
$RSYNC -r --delete --force src/bindings/node $TARGET_DIR/src/bindings/
echo " * src/bindings/javascript/pdg.js ==> $TARGET_DIR/lib/pdg.js"
$RSYNC src/bindings/javascript/pdg.js $TARGET_DIR/lib/
echo " * src/js ==> $TARGET_DIR/src/js"
$RSYNC -r --delete --force src/js/* $TARGET_DIR/lib/
echo " * src/inc ==> $TARGET_DIR/src/inc"
$RSYNC -r --delete --force --exclude=inc/pdg/app --exclude=inc/pdg/net src/inc $TARGET_DIR/src/
echo " * src/sys ==> $TARGET_DIR/src/sys"
$RSYNC -r --delete --force --exclude=sys/net --exclude=*/gles/*** --exclude=*/ios/*** --exclude=*/ipad/*** src/sys $TARGET_DIR/src/
$RSYNC src/sys/macosx/platform-image-macosx.mm $TARGET_DIR/src/sys/macosx/platform-image-macosx-objc.cxx
echo " * tools/node-pdg/* ==> $TARGET_DIR/"
$RSYNC -d --delete --force tools/node-pdg/* $TARGET_DIR/
$RSYNC LICENSE $TARGET_DIR/LICENSE
mv -f $TARGET_DIR/npm_ignore $TARGET_DIR/.npmignore
echo " * deps/chipmunk/include ==> $TARGET_DIR/deps/chipmunk/include"
$RSYNC -r --delete --force deps/chipmunk/include/* $TARGET_DIR/deps/chipmunk/include/
echo " * deps/chipmunk/src ==> $TARGET_DIR/deps/chipmunk/src"
$RSYNC -r --delete --force deps/chipmunk/src $TARGET_DIR/deps/chipmunk/
echo " * deps/chipmunk/LICENSE.txt ==> $TARGET_DIR/deps/chipmunk/LICENSE.txt"
$RSYNC deps/chipmunk/LICENSE.txt $TARGET_DIR/deps/chipmunk/
echo " * deps/glfw/include ==> $TARGET_DIR/deps/glfw/include"
$RSYNC -r --delete --force deps/glfw/include/* $TARGET_DIR/deps/glfw/include/
echo " * deps/glfw/src ==> $TARGET_DIR/deps/glfw/src"
$RSYNC -r --delete --force deps/glfw/src/* $TARGET_DIR/deps/glfw/src/
echo " * deps/glm ==> $TARGET_DIR/deps/glm"
$RSYNC -r --delete --force deps/glm $TARGET_DIR/deps/glm
echo " * deps/nlohmann ==> $TARGET_DIR/deps/nlohmann"
$RSYNC -r --delete --force deps/nlohmann $TARGET_DIR/deps/
for PDG_AUDIO_DEPENDENCY in dr-libs signalsmith-stretch signalsmith-linear; do
    $RSYNC -r --delete --force "deps/$PDG_AUDIO_DEPENDENCY" "$TARGET_DIR/deps/"
done
echo " * deps/SpriterPlusPlus ==> $TARGET_DIR/deps/SpriterPlusPlus"
$RSYNC -r --delete --delete-excluded --force --exclude=SpriterPlusPlus/nlohmann-json --exclude=SpriterPlusPlus/pugixml deps/SpriterPlusPlus $TARGET_DIR/deps/
echo " * deps/node/deps/zlib ==> $TARGET_DIR/deps/zlib"
$RSYNC -r --delete --force deps/node/deps/zlib $TARGET_DIR/deps/
echo " * deps/minizip ==> $TARGET_DIR/deps/minizip"
$RSYNC -r --delete --force deps/minizip $TARGET_DIR/deps/
echo " * deps/png ==> $TARGET_DIR/deps/png"
$RSYNC -r --delete --force deps/png $TARGET_DIR/deps/
cp "$TARGET_DIR/deps/png/scripts/pnglibconf.h.prebuilt" "$TARGET_DIR/deps/png/pnglibconf.h" || exit 1
touch "$TARGET_DIR/deps/png/.npmignore"
echo " * docs/javascript/man/* ==> $TARGET_DIR/"
$RSYNC -r --delete --force docs/javascript/man/* $TARGET_DIR/man/
echo " * VERSION ==> $TARGET_DIR/"
$RSYNC VERSION "$TARGET_DIR/" || exit 1
# VERSION is authoritative even when the package template has not been updated.
"${PDG_NODE:-node}" - "$TARGET_DIR" <<'NODE' || exit 1
const fs = require('fs');
const path = require('path');
const targetDir = process.argv[2];
const packagePath = path.join(targetDir, 'package.json');
const manifest = JSON.parse(fs.readFileSync(packagePath, 'utf8'));
manifest.version = fs.readFileSync(path.join(targetDir, 'VERSION'), 'utf8').trim();
fs.writeFileSync(packagePath, JSON.stringify(manifest, null, 2) + '\n');
NODE
"${PDG_NODE:-node}" "$PDG_ROOT/tools/typescript/build.js" || exit 1
"${PDG_NODE:-node}" "$PDG_ROOT/tools/typescript/stage.js" node "$TARGET_DIR" || exit 1
echo -e "${RESET} Copied all source files to $TARGET_DIR."
