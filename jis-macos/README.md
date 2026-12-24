# Deskflow macOS JIS 1.27.0-jis.1

Apple Silicon・Intel Mac 向けの非公式版。公式 deskflow/deskflow の v1.27.0 がベースです。[リリース一覧](https://github.com/saburahu/deskflow-jis/releases)から取得できます。

Mac サーバーの JIS ￥キーが単独の U+00A5 に変換された場合、U+005C を送ります。Shift＋￥のパイプ、他言語の記号、複数文字の変換結果、英数・かなは既存の処理を通します。すべてのクライアントに適用され、このキーから円記号そのものを送りたい場合には適しません。

## 導入

| Mac | ダウンロード | Windows 版 Deskflow への接続 |
|---|---|---|
| Apple Silicon | [arm64 版 ZIP](https://github.com/saburahu/deskflow-jis/releases/download/v1.27.0-macos-jis.1/Deskflow-1.27.0-jis.1-macOS-arm64.zip) | 実機で確認済み |
| Intel（macOS Sequoia 15.0 以降） | [x86_64 版 ZIP](https://github.com/saburahu/deskflow-jis/releases/download/v1.27.0-macos-jis.1/Deskflow-1.27.0-jis.1-macOS15-x86_64.zip) | 実機で確認済み |

Mac をサーバー、Windows をクライアントとして両版で接続を確認しました。Mac の種類は Apple メニューの「この Mac について」で確認できます。

SHA-256 は Apple Silicon 版には [SHA256SUMS](https://github.com/saburahu/deskflow-jis/releases/download/v1.27.0-macos-jis.1/SHA256SUMS)、Intel 版には [専用の .sha256 ファイル](https://github.com/saburahu/deskflow-jis/releases/download/v1.27.0-macos-jis.1/Deskflow-1.27.0-jis.1-macOS15-x86_64.zip.sha256) を使用してください。

お使いの Mac に合う ZIP を展開し、Deskflow.app をアプリケーションにコピーしてください。既存の Deskflow がある場合は先にバックアップします。Synergy との同時起動を避け、アクセシビリティを許可してください。ローカル署名で Apple 未公証です。OS が拒否した場合は保護を無効化せず、ソースビルドを検討してください。

Windows で入力文字を確認するには、IME をオフにして PowerShell で `[int][char](Read-Host)` を入力ごとに実行し、￥は 92、Shift＋￥は 124 になることを確認してください。

## Build from source (Apple Silicon)

Use a clean working directory with this checkout named src and the release dependency source archives in assets/. Build environment: Apple Silicon macOS 27.3.1, Apple Clang 21, CMake 3.31.6 (Unix Makefiles), Qt macOS SDK 6.8.3 (qtbase, qttools, qtsvg, qttranslations), Homebrew OpenSSL 4.1.1 static libraries and Python 3. For OpenSSL from the supplied archive use perl Configure darwin64-arm64-cc enable-ec_nistp_64_gcc_128 --prefix=/absolute/prefix --libdir=lib followed by make and make install_sw. Set OPENSSL_ROOT_DIR to that prefix.

    export QT_ROOT=/absolute/path/to/6.8.3/macos
    export OPENSSL_ROOT_DIR=/opt/homebrew/opt/openssl
    bash src/jis-macos/config.sh
    cmake --build build -j 8 --target OSXKeyStateTests deskflow-core Deskflow
    bash src/jis-macos/tests.sh
    bash src/jis-macos/package.sh

Select ABC, US or US International PC for the tests. Only the test executables override LMGetKbdType (40 ANSI, 42 JIS). The distributed app reports 1.27.0.2 (e10ad6f2), the commit before adding these packaging files. Git metadata and signing may cause rebuild differences. See NOTICE.md and LICENSE.


### Intel x86_64 (macOS 15+)

Use the same Deskflow sources, Qt universal SDK and dependencies. Build OpenSSL separately with MACOSX_DEPLOYMENT_TARGET=15.0 and configure target darwin64-x86_64-cc with no-shared no-tests -mmacosx-version-min=15.0. Use make build_libs and make install_dev into a separate prefix. Set OPENSSL_ROOT_DIR to that prefix and include LICENSE.txt and AUTHORS.md there.

In a clean build directory, change the CMake architecture in config.sh to x86_64 and add -DCMAKE_OSX_DEPLOYMENT_TARGET=15.0. Build deskflow-core and Deskflow. The tests.sh override is ARM-only. Use the same translations and licenses. For packaging, use ditto --arch x86_64 on the universal Qt frameworks and plugins, set LSMinimumSystemVersion to 15.0 in Info.plist, and ensure the executable rpath points to @loader_path/../Frameworks. Sign nested binaries and frameworks before the app. Use the Intel ZIP filename above. Verify the extracted bundle with codesign --verify --strict --deep and check every Mach-O using lipo and otool.
