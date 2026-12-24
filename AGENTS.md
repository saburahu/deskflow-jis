# Deskflow JIS の更新担当者へ

目的は [Deskflow 本家](https://github.com/deskflow/deskflow) の安定版に Mac 用の JIS 修正を移植し、[公開 Fork](https://github.com/saburahu/deskflow-jis) の同じ Release に Apple Silicon と Intel のアプリを置くこと。この文書は作業手順であり、単独で公開やインストールを指示するものではない。

## 入口と実績

- **master は旧 Synergy の履歴**。ビルド元に使わない。初回の参照先は [mac-jis-v1.27.0](https://github.com/saburahu/deskflow-jis/tree/mac-jis-v1.27.0) の `jis-macos/` と [Release](https://github.com/saburahu/deskflow-jis/releases/tag/v1.27.0-macos-jis.1)。以降は最新の JIS リリースに対応するブランチも確認。タグ後に Intel 手順が追加されたためタグだけでは不足する。
- 1.27.0-jis.1 は両 Mac 実機から Windows 版 Deskflow への接続を利用者が確認済み。全 OS 版や個別キーの実機確認までは意味しない。**新版に過去の確認済み表示を引き継がない**。
- 検証環境は Apple Silicon、macOS 27.3.1、Apple Clang 21、CMake 3.31.6、Unix Makefiles、Qt 6.8.3 universal、OpenSSL 4.1.1 静的リンク。Intel は macOS Sequoia 15.0 以上。ARM の最小 OS は実バイナリで確認する。

## 1. 公式タグから独立ブランチを作る

GitHub の deskflow/deskflow の Releases/latest で安定版を確認。対象タグ、リリースノート、上流の既修正、依存条件、Intel SDK 対応、ライセンス変更を調べる。過去タグは上書きしない。以下は空白のない新規作業ディレクトリで Bash を使う例。gh は GitHub 連携や公式 REST API でも代替可。

```bash
set -euo pipefail
ROOT=$PWD
REPO=saburahu/deskflow-jis
BASE=$(gh release view --repo deskflow/deskflow --json tagName --jq .tagName)
VER=${BASE#v}
REV=1  # 同じ上流版の再リリースなら未使用番号に進める
TAG="v$VER-macos-jis.$REV"
BR="mac-jis-v$VER"
PREV=mac-jis-v1.27.0  # 直近の保守ブランチに合わせる
git clone --no-single-branch "https://github.com/$REPO.git" src
git -C src remote add upstream https://github.com/deskflow/deskflow.git
git -C src fetch upstream "refs/tags/$BASE"
UP=$(git -C src rev-parse 'FETCH_HEAD^{commit}')
git -C src switch -c "$BR" "$UP"
git -C src diff 081f6478e654a112168879e67a41ce7d7e4ae3af e10ad6f2 -- src/lib/platform src/unittests/platform
```

既存の同版ブランチを更新する場合はその先端から分岐する。上流と同名の新規ファイルがあれば内容を比較して統合する。初回の実装は `d1eff89`、イベント試験は `e10ad6f2`。適合する場合のみ順に cherry-pick。以降の差分も確認する。`git -C src restore --source="origin/$PREV" -- jis-macos AGENTS.md` で手順と配布ツールを継承できる。README は上流の情報を残しつつ Fork 版の案内を統合する。

### 挙動と回帰条件

`OSXKeyState::mapKeyFromEvent` の UCKeyTranslate 成功後、`kVK_JIS_Yen`（93）かつ出力長 1 かつ U+00A5 の場合だけ U+005C にする。`OSXJisKey.h` の normalizeJisYen を参照。Shift でパイプを強制しない。物理キーのみの固定変換では French の @/#、Spanish の角括弧などが失われる。ANSI 42、複数文字、デッドキー、キー解放、AltGr、英数→Zenkaku、かな→Henkan の既存経路を維持。全接続先に作用し、このキーから円記号自体は送れなくなることを明記。上流で解消済みなら重複適用せず試験で確認。

## 2. 準備と ARM ビルド

作業ルート直下に src、build、final、intel、assets を配置。既存の final があると package.sh はコピーを省略するので毎回新しいルートを使う。公式 SDK と依存物を検証し、必要なら次の例を調整する。

```bash
python3 -m venv tools
tools/bin/pip install cmake==3.31.6 aqtinstall==3.3.0
tools/bin/aqt install-qt mac desktop 6.8.3 clang_64 -O qt --archives qtbase qttools qtsvg qttranslations
export QT_ROOT="$ROOT/qt/6.8.3/macos"
export QT_TRANSLATIONS="$QT_ROOT/translations"
export PATH="$ROOT/tools/bin:$QT_ROOT/bin:$PATH"
export OPENSSL_ROOT_DIR="$(brew --prefix openssl@4)"
mkdir -p assets intel
lipo -archs "$QT_ROOT/lib/QtCore.framework/QtCore"
```

- Qt に arm64 と x86_64 の両方が必要。`qtbase_en.qm` と日本語等の翻訳を確認。Qt 6.8.3 の場合 [Qt アーカイブ](https://download.qt.io/archive/qt/6.8/6.8.3/submodules/) の qtbase、qtsvg、qttranslations の `*-everywhere-src-6.8.3.tar.xz` と [OpenSSL](https://github.com/openssl/openssl/releases) の実リンク版ソースを assets に保存。Qt の .sha256、OpenSSL の署名または Homebrew の formula のソース SHA-256 と照合する。
- **固定値の更新が必要**。`git -C src grep -nE '1\.27\.0|6\.8\.3|4\.1\.1|arm64|jis\.1' -- jis-macos README.md` で ZIP 名、NOTICE、タグ URL、notices.py、SDK、翻訳一覧を確認。変更ファイルの日付と内容、著作権、OpenSSL 例外の継続を記載。修正、試験、パッケージ手順は対象コミットに含める。既存のローカル補助スクリプトにある旧タグ・認証・パスを流用しない。
- `config.sh` は古い Qt が AGL を要求する環境向けの設定を含む。新 SDK で不要なら見直す。Qt の NEON エラーは通常の Mac ターミナルで再確認。翻訳は lupdate による原稿更新を避け lrelease で公式 .ts をコンパイルする。

```bash
bash src/jis-macos/config.sh
cmake --build build -j 8 --target OSXKeyStateTests deskflow-core Deskflow
bash src/jis-macos/tests.sh
bash src/jis-macos/package.sh
```

入力ソースは ABC、US、US International PC のいずれか。tests.sh は ARM 上のテスト専用リンクで LMGetKbdType を 40/42 に差し替える。`build/src/unittests/platform/{40,42}.log` の失敗・スキップなし、各12比較（4キー条件×押下・反復・解放）を確認。リンク行の構造が変わったらモックの組み込みを確認。出荷用には混ぜない。

## 3. Intel 版を別ビルドする

ARM の OpenSSL を混ぜない。前回は個人パスを除くため OpenSSL を再生成しリンクし直した。下記は最初から汎用 prefix で構築し DESTDIR に隔離する方法。1.27.0 の手順を整理した例であり、新版の生成物で再検証すること。

```bash
(
cd "$ROOT/intel"
export MACOSX_DEPLOYMENT_TARGET=15.0
SSL=openssl-4.1.1
tar xzf "../assets/$SSL.tar.gz"
(cd "$SSL"
 ./Configure darwin64-x86_64-cc no-shared no-tests --prefix=/usr/local --openssldir=/etc/ssl --libdir=lib -mmacosx-version-min=15.0
 make -j 6 build_libs
 make install_dev DESTDIR="$ROOT/intel/stage")
export OPENSSL_ROOT_DIR="$PWD/stage/usr/local"
lipo -archs "$OPENSSL_ROOT_DIR/lib/libcrypto.a"
export CXXFLAGS="-ffile-prefix-map=$ROOT=. -ffile-prefix-map=$QT_ROOT=qt"
export OBJCXXFLAGS="$CXXFLAGS"
cmake -S ../src -B build -G 'Unix Makefiles' -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_OSX_ARCHITECTURES=x86_64 -DCMAKE_OSX_DEPLOYMENT_TARGET=15.0 \
  -DCMAKE_PREFIX_PATH="$QT_ROOT" -D_QT_QM_FILE="$QT_TRANSLATIONS/qtbase_en.qm" \
  -DOPENSSL_ROOT_DIR="$OPENSSL_ROOT_DIR" -DOPENSSL_INCLUDE_DIR="$OPENSSL_ROOT_DIR/include" \
  -DOPENSSL_SSL_LIBRARY="$OPENSSL_ROOT_DIR/lib/libssl.a" \
  -DOPENSSL_CRYPTO_LIBRARY="$OPENSSL_ROOT_DIR/lib/libcrypto.a" \
  -DBUILD_INSTALLER=OFF -DSKIP_BUILD_TESTS=ON \
  -DWrapOpenGL_AGL=/System/Library/Frameworks/OpenGL.framework
cmake --build build -j 8 --target OSXKeyStateTests deskflow-core Deskflow
)
```

確認済みの同一版 ARM バンドルには universal の Qt が入っていた。事前に全 framework・plugin に x86_64 があることを確認。欠ける場合は Intel ビルドの複製に同じ universal SDK の macdeployqt を実行し、必要な翻訳・ライセンスを追加する。下記は ROOT で実行する。

```bash
APP=intel/out/Deskflow.app
mkdir -p intel/out
ditto --arch x86_64 final/Deskflow.app "$APP"
C="$APP/Contents"
B=intel/build/bin/Deskflow.app/Contents
mkdir -p "$C/MacOS"
cp "$B/Info.plist" "$C/"
plutil -replace LSMinimumSystemVersion -string 15.0 "$C/Info.plist"
cp "$B/MacOS/Deskflow" "$B/MacOS/deskflow-core" "$C/MacOS/"
otool -l "$C/MacOS/Deskflow" | grep -A2 LC_RPATH
# 実際の旧 rpath が下記と一致する場合のみ実行
install_name_tool -rpath "$QT_ROOT/lib" @loader_path/../Frameworks "$C/MacOS/Deskflow"
sed 's/macOS arm64/macOS x86_64/g' src/jis-macos/NOTICE.md > "$C/Resources/NOTICE.md"
for f in "$C"/Frameworks/*.framework "$C"/PlugIns/*/*.dylib "$C/MacOS/deskflow-core" "$APP"; do
  codesign -fs - "$f"
done
codesign --verify --strict --deep "$APP"
XZIP="Deskflow-$VER-jis.$REV-macOS15-x86_64.zip"
ditto -c -k --norsrc --keepParent "$APP" "assets/$XZIP"
```

## 4. 配布 ZIP の確認

- 両 ZIP を別々の空フォルダに `ditto -x -k` で展開。`codesign --verify --strict --deep` と `plutil -lint` を実行。全シンボリックリンクがバンドル内で解決することを確認。
- `find Deskflow.app -type f -exec file {} + | grep Mach-O` で列挙し、各ファイルの `lipo -archs`、`otool -arch x86_64 -l` の minos、`otool -L` と LC_RPATH を確認。前回 Intel は GUI・Core・Qt 6本・プラグイン10本の計18本が x86_64、minos は本体15.0、Qt 12.0。Intel は全て15.0以下必須。ARM は全て arm64 スライス必須。システム以外は @rpath や @loader_path から同梱物に解決すること。個人のホームや Homebrew パス、秘密情報が混入していないこと。
- 実行可能な環境で Deskflow と deskflow-core の --version を実行。Rosetta がない ARM では Intel の実行確認はできない。tests.sh は ARM 用。Intel 向けには OSXJisKey.h の normalizeJisYen を static_assert で検査（93,1,165→92、93,1,124→124、42,1,165→165、93,2,165→165、93,1,64→64）。clang++ -arch x86_64 -mmacosx-version-min=15.0 -std=c++20 -c を使う。コンパイル成功と実機動作を区別する。
- 実機では既存の共有アプリと競合させず各 Mac サーバーから Windows 版 Deskflow に接続。IME OFF で PowerShell `[int][char](Read-Host)` を毎回実行し ￥=92、Shift＋￥=124。英数・かな、長押しと解放、ANSI、他言語、再接続を確認。実施した項目だけを版別に報告。ローカル署名・Apple 未公証であることを明記。OS の保護は解除しない。

## 5. 公開と照合

1. `git -C src diff --stat "$UP"`、追跡ファイル、作者情報、ライセンスをレビュー。GPLv2 本文、OpenSSL 例外、Qt と OpenSSL の表示・対応ソースを同じ Release に含める。ソース ZIP や鍵、トークン、設定、ログを作業ツリーに混ぜない。Synergy の非公開リポジトリや旧アプリは対象外。
2. 公開依頼の範囲で origin の専用ブランチに push。既存タグ・配布物は上書きしない。ソースは実際にビルドしたコミットから作る。下記は assets に今回の配布対象だけを置いた場合の例。notes.md は ROOT に作り、両ダウンロード URL、最低 OS、前節の確認範囲、署名、変更点・制限、ライセンス、ソースとハッシュの案内を記載する。

```bash
SHA=$(git -C src rev-parse HEAD)
git -C src push -u origin "$BR"
git -C src archive --prefix=src/ --format=tar.gz "$SHA" > "assets/Deskflow-$VER-jis.$REV-source.tar.gz"
(cd assets && shasum -a 256 *.zip *.tar.gz *.tar.xz > SHA256SUMS && shasum -a 256 -c SHA256SUMS)
gh release create "$TAG" assets/*.zip assets/*.tar.gz assets/*.tar.xz assets/SHA256SUMS \
  --repo "$REPO" --target "$SHA" --draft --latest=false \
  --title "Deskflow $VER JIS for macOS (Apple Silicon & Intel) · jis.$REV" --notes-file notes.md
gh release view "$TAG" --repo "$REPO" --json assets,body,isDraft
```

3. 初回は Intel 後付けのため個別 .sha256。新規同時公開なら両版を一つの SHA256SUMS に含める。GitHub API の各 asset の digest とローカル SHA-256 を照合し、値がなければ再取得して比較。中断時は既存 draft を確認し不足分だけ追加する。確認後 `gh release edit "$TAG" --repo "$REPO" --draft=false --latest=false`。gh がない場合は GitHub REST API の releases 作成、upload_url、PATCH で同じ順序を守る。認証情報は出力・保存しない。
4. 新タグ、公開状態、両 ZIP のリンク、ハッシュ、ソースの取得を確認する。`master` と対象ブランチの README、`jis-macos/README.md`、両方の AGENTS.md、リポジトリのホームページが旧版を指していれば更新。master には旧 Synergy のファイルを残す。公開 URL、対象コミット、検証済み事項と未確認事項を利用者に報告する。
