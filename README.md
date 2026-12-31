# Deskflow JIS for macOS

**Mac のキーボードとマウスで Windows を操作。日本語キーボードの ￥ キーからも、Windows のファイルパスを入力できるように。**

Mac をメインに使いながら、隣の Windows PC も同じキーボードとマウスで操作したい。そんな使い方のための [Deskflow](https://github.com/deskflow/deskflow) の非公式 macOS 版です。

この修正版は、Mac の JIS キーボードから Windows を操作するとき、￥ キーが円記号（U+00A5）になってバックスラッシュを入力できない問題に対応します。たとえば PowerShell やエクスプローラーで Windows のパスを入力できます。Shift＋￥ のパイプや英数・かな、他言語の記号は従来の処理を維持します。

## ダウンロード

**Deskflow 1.27.0-jis.1** · Mac をサーバー、Windows をクライアントとして動作確認済み。

| お使いの Mac | アプリ | SHA-256 |
|---|---|---|
| Apple Silicon | [arm64 版 ZIP](https://github.com/saburahu/deskflow-jis/releases/download/v1.27.0-macos-jis.1/Deskflow-1.27.0-jis.1-macOS-arm64.zip) | [SHA256SUMS](https://github.com/saburahu/deskflow-jis/releases/download/v1.27.0-macos-jis.1/SHA256SUMS) |
| Intel（macOS Sequoia 15.0 以降） | [x86_64 版 ZIP](https://github.com/saburahu/deskflow-jis/releases/download/v1.27.0-macos-jis.1/Deskflow-1.27.0-jis.1-macOS15-x86_64.zip) | [専用チェックサム](https://github.com/saburahu/deskflow-jis/releases/download/v1.27.0-macos-jis.1/Deskflow-1.27.0-jis.1-macOS15-x86_64.zip.sha256) |

Mac の種類は Apple メニューの「この Mac について」で確認できます。

## 使い方

1. お使いの Mac に合う ZIP を展開し、Deskflow.app をアプリケーションフォルダにコピーします。既存の Deskflow は先にバックアップしてください。
2. Mac 側で Deskflow をサーバーとして設定します。必要なアクセシビリティ権限を確認してください。
3. Windows 側では通常の Deskflow をクライアントとして使い、Mac に接続します。

[詳しい導入手順・ビルド方法](https://github.com/saburahu/deskflow-jis/blob/mac-jis-v1.27.0/jis-macos/README.md) · [リリースノート](https://github.com/saburahu/deskflow-jis/releases/tag/v1.27.0-macos-jis.1)

## 変更点と注意事項

- ￥ キーの単独の円記号（U+00A5）出力をバックスラッシュ（U+005C）に変換します。フォントによっては U+005C も ￥ と表示されます。Shift＋￥ のパイプ、他言語の記号、複数文字の変換結果、英数・かなは変更しません。
- 変換はすべてのクライアントに適用されます。このキーで円記号そのものを送りたい場合には適しません。
- 両版とも macOS 27.3.1 でビルドしたローカル署名版で、Apple 未公証です。OS に起動を拒否された場合は保護を無効化せず、ソースビルドを検討してください。すべての macOS バージョンでの動作を保証するものではありません。
- Synergy との同時起動は避けてください。

## ソース・ライセンス

[Deskflow v1.27.0](https://github.com/deskflow/deskflow) ベースの非公式ビルドです。Deskflow や Symless による公式製品ではなく、無保証です。GPLv2（該当箇所の OpenSSL リンク例外を含む）。[ライセンス・クレジット・依存ライブラリの詳細](https://github.com/saburahu/deskflow-jis/blob/mac-jis-v1.27.0/jis-macos/NOTICE.md) と配布物のソースをご確認ください。

既定の master は旧 Synergy の履歴を保存しています。Deskflow 版の修正ソースは [mac-jis-v1.27.0 ブランチ](https://github.com/saburahu/deskflow-jis/tree/mac-jis-v1.27.0) です。ビルドする場合は次のコマンドで取得してください。

~~~sh
git clone --branch mac-jis-v1.27.0 https://github.com/saburahu/deskflow-jis.git src
~~~

## English

Share your Mac's keyboard and mouse with a Windows PC, without losing the backslash key when using a Japanese JIS keyboard. This unofficial Deskflow 1.27.0 macOS build sends a backslash (U+005C) when the JIS Yen key produces a single yen sign (U+00A5), making Windows paths easy to type. Other symbols, including Shift+Yen (pipe), retain the original handling.

Both Apple Silicon and Intel Mac builds have been tested as servers with a Windows Deskflow client. Choose the download for your Mac above; the Intel build requires macOS 15 or later. The conversion applies to all clients. Builds are locally signed, not Apple-notarized, and provided without warranty. See the build instructions and NOTICE for details and licenses. Use the mac-jis-v1.27.0 branch for Deskflow; the default branch retains historical Synergy sources.
