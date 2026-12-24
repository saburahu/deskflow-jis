#!/bin/bash
# SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
set -e
qt=${QT_ROOT:?Set QT_ROOT to your Qt 6.8.3 macos directory}
export PATH="$qt/bin:$PATH"
export CXXFLAGS="-ffile-prefix-map=$PWD=. -ffile-prefix-map=$qt=qt"
export OBJCXXFLAGS="$CXXFLAGS"
cmake -D_QT_QM_FILE="${QT_TRANSLATIONS:-$qt/translations}/qtbase_en.qm" -S src -B build -DCMAKE_PREFIX_PATH="$qt" -DOPENSSL_ROOT_DIR=${OPENSSL_ROOT_DIR:-/opt/homebrew/opt/openssl} -DBUILD_INSTALLER=OFF -DSKIP_BUILD_TESTS=ON -DCMAKE_BUILD_TYPE=Release -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_INSTALL_PREFIX="$PWD/stage" -DWrapOpenGL_AGL=/System/Library/Frameworks/OpenGL.framework
