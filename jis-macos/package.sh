#!/bin/bash
# SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
set -eu
export PATH="${QT_ROOT:?}/bin:$PATH"
a=final/Deskflow.app
qttr=${QT_TRANSLATIONS:-$QT_ROOT/translations}
ssl=${OPENSSL_ROOT_DIR:-/opt/homebrew/opt/openssl}
mkdir -p final assets
if [[ ! -e "$a" ]]; then
  ditto build/bin/Deskflow.app "$a"
  macdeployqt "$a" -executable="$a/Contents/MacOS/deskflow-core" -codesign=-
fi
res="$a/Contents/Resources"
mkdir -p "$res/translations"
for lang in en es it ja ko ru zh_CN; do
  lrelease "src/translations/deskflow_$lang.ts" -qm "$res/translations/deskflow_$lang.qm"
  cp "$qttr/qtbase_$lang.qm" "$res/translations/qt_$lang.qm"
done
cp -R src/LICENSE src/LICENSES src/jis-macos/NOTICE.md "$res/"
cp "$ssl/LICENSE.txt" "$res/LICENSES/OpenSSL.txt"
cp "$ssl/AUTHORS.md" "$res/LICENSES/OpenSSL-AUTHORS.md"
python3 src/jis-macos/notices.py "$res/LICENSES"
codesign -fs - "$a/Contents/MacOS/deskflow-core"
codesign -fs - "$a"
codesign --verify --strict --deep "$a"
ditto -c -k --norsrc --keepParent "$a" assets/Deskflow-1.27.0-jis.1-macOS-arm64.zip
