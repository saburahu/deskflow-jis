# Deskflow JIS for macOS

Apple Silicon Mac をサーバーにして JIS キーボードを使うための、[Deskflow](https://github.com/deskflow/deskflow) の非公式版です。Mac が ￥ キーを円記号（U+00A5）に変換した場合に、バックスラッシュ（U+005C）を送ります。Shift＋￥ のパイプや他言語の記号は従来の変換を維持します。

**[macOS arm64 版をダウンロード（ZIP）](https://github.com/saburahu/deskflow-jis/releases/download/v1.27.0-macos-jis.1/Deskflow-1.27.0-jis.1-macOS-arm64.zip)**

- [リリースノート・SHA256SUMS・対応ソース](https://github.com/saburahu/deskflow-jis/releases/tag/v1.27.0-macos-jis.1)
- [導入手順とビルド方法](https://github.com/saburahu/deskflow-jis/blob/mac-jis-v1.27.0/jis-macos/README.md)
- [修正版ソース（mac-jis-v1.27.0）](https://github.com/saburahu/deskflow-jis/tree/mac-jis-v1.27.0)

macOS 27.3.1 でビルドしたローカル署名版です。Apple 未公証のため起動を拒否される場合があります。Windows 実機との接続は未検証です。変換はすべての接続先に適用されます。

## ブランチについて

既定の master は旧 Synergy の履歴を保存しています。Deskflow 版をビルドする場合は次のコマンドで取得してください。

```sh
git clone --branch mac-jis-v1.27.0 https://github.com/saburahu/deskflow-jis.git src
```

Unofficial Apple Silicon build based on Deskflow v1.27.0. The macOS server sends a backslash for single yen-sign output from the JIS Yen key. Use the branch above for Deskflow. The default branch contains historical Synergy sources.
