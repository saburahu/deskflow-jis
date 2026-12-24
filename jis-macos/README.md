# Deskflow macOS JIS 1.27.0-jis.1

非公式 Apple Silicon 版。公式 deskflow/deskflow の v1.27.0 がベースです。[リリース一覧](https://github.com/saburahu/deskflow-jis/releases)から取得できます。

Mac サーバーの JIS ￥キーが単独の U+00A5 に変換された場合、U+005C を送ります。Shift＋￥のパイプ、他言語の記号、複数文字の変換結果、英数・かなは既存の処理を通します。すべてのクライアントに適用され、このキーから円記号そのものを送りたい場合には適しません。

## 導入

Release の macOS-arm64.zip を展開し、Deskflow.app をアプリケーションにコピーしてください。既存の Deskflow がある場合は先にバックアップします。Synergy との同時起動を避け、アクセシビリティを許可してください。ローカル署名で Apple 未公証です。OS が拒否した場合は保護を無効化せず、ソースビルドを検討してください。

Windows JIS 実機は未検証です。IME をオフにして PowerShell で `[int][char](Read-Host)` を入力ごとに実行し、￥は 92、Shift＋￥は 124 になることを確認してください。

## Build from source

Use a clean working directory with this checkout named src and the release dependency source archives in assets/. Build environment: Apple Silicon macOS 27.3.1, Apple Clang 21, CMake 3.31.6 (Unix Makefiles), Qt macOS SDK 6.8.3 (qtbase, qttools, qtsvg, qttranslations), Homebrew OpenSSL 4.1.1 static libraries and Python 3. For OpenSSL from the supplied archive use perl Configure darwin64-arm64-cc enable-ec_nistp_64_gcc_128 --prefix=/absolute/prefix --libdir=lib followed by make and make install_sw. Set OPENSSL_ROOT_DIR to that prefix.

    export QT_ROOT=/absolute/path/to/6.8.3/macos
    export OPENSSL_ROOT_DIR=/opt/homebrew/opt/openssl
    bash src/jis-macos/config.sh
    cmake --build build -j 8 --target OSXKeyStateTests deskflow-core Deskflow
    bash src/jis-macos/tests.sh
    bash src/jis-macos/package.sh

Select ABC, US or US International PC for the tests. Only the test executables override LMGetKbdType (40 ANSI, 42 JIS). The distributed app reports 1.27.0.2 (e10ad6f2), the commit before adding these packaging files. Git metadata and signing may cause rebuild differences. See NOTICE.md and LICENSE.
