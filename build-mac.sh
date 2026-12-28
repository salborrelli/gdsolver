#!/bin/sh
# Builds the Mac (Apple silicon) package: build-mac/gdsolver-mac.solver.geode
# Needs: Xcode command line tools, cmake, ninja, the Geode CLI ("geode"), GEODE_SDK = a Geode 6.0.0 checkout with bin/6.0.0/Geode.dylib,
# and GEODE_BINDINGS_REPO_PATH = geode-sdk/bindings at 761093ae54525edd1ffb291e393fd7e91cacea79 or newer
# (older ones hold wrong Apple silicon addresses: LevelPage::onPlay, DS_Dictionary::saveRootSubDictToCompressedFile).
set -e
cd "$(dirname "$0")"
cmake -S . -B build-mac -G Ninja -DCMAKE_BUILD_TYPE=Release -DGDSOLVER_BUILD_DP=OFF \
      -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=13.3 -DGEODE_DONT_INSTALL_MODS=ON
cmake --build build-mac --parallel "${JOBS:-4}"
