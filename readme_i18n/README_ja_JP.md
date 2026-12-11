<p align="center">
  <a href="https://opensource.org/license/agpl-v3"><img src="https://img.shields.io/badge/License-AGPL_v3-blue.svg?color=3F51B5&style=for-the-badge&label=License&logoColor=000000&labelColor=ececec" alt="ライセンス: AGPLv3"></a>
  <img src="https://img.shields.io/badge/C++-20-blue.svg?style=for-the-badge&logo=cplusplus&logoColor=000000&labelColor=ececec" alt="C++20">
  <img src="https://img.shields.io/badge/JUCE-8-orange.svg?style=for-the-badge&labelColor=ececec" alt="JUCE 8">
  <img src="https://img.shields.io/badge/Platform-Win%20%7C%20Mac-lightgrey.svg?style=for-the-badge&labelColor=ececec" alt="プラットフォーム">
  <img src="https://img.shields.io/badge/Format-VST3%20%7C%20AU%20%7C%20Standalone-green.svg?style=for-the-badge&labelColor=ececec" alt="フォーマット">
</p>

<p align="center">
  <img src="../assets/icon.png" width="120" alt="OpenVoxTuner アイコン">
</p>

<h1 align="center">OpenVoxTuner</h1>

<h3 align="center">ボーカルのためのリアルタイムピッチ補正・ハーモニー生成</h3>

<p align="center">
  VST3 / AU / Standalone &mdash; JUCE 8 (C++20) で構築
</p>

<p align="center">
  <a href="#機能">機能</a> &bull;
  <a href="#スクリーンショット">スクリーンショット</a> &bull;
  <a href="#ライセンス">ライセンス</a> &bull;
  <a href="#ビルド">ビルド</a> &bull;
  <a href="https://openvoxtuner.eiffelbs.ovh" target="_blank">ウェブサイト</a> &bull;
  <a href="https://ovtdocs.eiffelbs.ovh" target="_blank">ドキュメント</a>
</p>

<p align="center">
  <a href="../README.md">English</a> &mdash;
  <a href="README_fr_FR.md">Fran&ccedil;ais</a> &mdash;
  <a href="README_de_DE.md">Deutsch</a> &mdash;
  <a href="README_es_ES.md">Espa&ntilde;ol</a> &mdash;
  &#26085;&#26412;&#35486; &mdash;
  <a href="README_zh_CN.md">&#20013;&#25991;</a>
</p>

## 目次

[スクリーンショット](#スクリーンショット) &bull;
[機能](#機能) &bull;
[なぜ OpenVoxTuner なのか](#なぜ-openvoxtuner-なのか) &bull;
[リポジトリ構造](#リポジトリ構造) &bull;
[ライセンス](#ライセンス) &bull;
[プロジェクトを支援する](#プロジェクトを支援する) &bull;
[開発者ライセンス](#開発者ライセンス) &bull;
[コントリビュート](#コントリビュート) &bull;
[ビルド](#ビルド) &bull;
[ドキュメント](#ドキュメント)

---

## スクリーンショット

**1.0 の新機能** — [新機能を見る](../docs/releases/v1.0.0.ja.md)

<p align="center">
  <img src="../assets/screenshots/main_screen.png" width="80%" alt="OpenVoxTuner メインウィンドウ">
</p>

<details>
<summary><strong>その他のスクリーンショット...</strong></summary>

<p align="center">
  <img src="../assets/screenshots/curve_editor.png" width="45%" alt="カーブエディター">
  <img src="../assets/screenshots/curve_pianoroll.png" width="45%" alt="ピアノロールビュー">
</p>
<p align="center">
  <img src="../assets/screenshots/harmony_types.png" width="80%" alt="ハーモニータイプ">
</p>
<p align="center">
  <img src="../assets/screenshots/guided_tour.png" width="80%" alt="ガイドツアー">
</p>
<p align="center">
  <img src="../assets/screenshots/effects_open.png" width="45%" alt="開いた Effects フレーム">
  <img src="../assets/screenshots/reverb_sends.png" width="45%" alt="リバーブセンド">
</p>

</details>

## 機能

### ピッチ補正

- **オートモード** — 14 種類のスケールによるスケール量子化（メジャー、マイナー、ペンタトニック、ブルース、ドリアン、フリジア、リディア、ミクソリディア、ロクリア、クロマティック、カスタム...）
- **グラフィックモード** — 独自のピッチカーブを描画（グラフィカルエディター：スナップ、グリッド、コピー/ペースト、Undo/Redo）
- **補正モード** — Modern（タイト）または Transparent（ソフト）なキャラクター
- **Speed & Amount** — 戻りエンベロープとドライ/ウェットミックスにより、自然またはロボット的なレスポンスを実現
- **Humanize** — 微かなランダムな変動を加え、より自然なサウンドに（0〜50 セント）
- **Vibrato Preserve** — 補正を通して歌手の自然なビブラートを保持（0〜100 %）
- **声質タイプ** — ピッチ検出の範囲を制限（Universal、Bass、Baritone、Tenor、Alto、Soprano） オプションのモードでは歌声のテッシトゥーラを測定し、合うレジスターを提案したり、自動で適用したりします。
- **レイテンシーモード** — Direct Monitoring、Low Latency、Quality、Safe

### キー検出

- **Auto** — オーディオ入力からのリアルタイムキー検出（Krumhansl-Schmuckler プロファイル）
- **OpenVoxKey** — 共有メモリ IPC 経由のコンパニオンブリッジ
- **Sidechain** — 専用 Sidechain バスで伴奏を解析

### エフェクト

- **フォルマント処理** — 3モード（Legacy、MultiFormant、Allpass）と複数の保持戦略
- **リバーブ** — 短いルームと長いホールの2つの共有ルームに、ボイスごとの量で供給します。リードやハーモニーをオンにして、各ボイスが各ルームにどれだけ行くか設定できます。サイドチェーンダッカーが、歌声の下でルームとテンポディレイのエコーを下げ、フレーズの合間に再び花開かせます。
- **ディエッサー** — シビランスを抑えます。帯域はボイス・タイプに追従します。
- **サチュレーション** — 出力にドライブと温かみを加え、レベルは自動で保持されます。
- **テンポ同期ディレイ** — ホスト（またはARA）のテンポに同期したステレオのピンポンディレイ。1/8から1/2（付点音符含む）のディビジョン、ミックスとフィードバック付きです。
- **ノイズゲート** — スレッショルド制御付き入力ゲート（-80 〜 0 dB）
- **アップワードコンプレッサー** — ピッチ検出前に静かな部分を持ち上げる

### ハーモニーエンジン

- **Use Voice モード** — 生ボイスを 1〜4 声のハーモニーにピッチシフト、ステレオパン付き
- **Synth モード** — 合成ハーモニートーン（Choir、Organ）と調整可能なトーンカラー
- **22 種類のハーモニー** — 間隔（3 度/4 度/5 度/8 度 上/下）、Vocal Stack、Power Chord、Drone、ユニゾン...
- **ハーモニー制御** — Gain Match（自動 RMS バランシング）、Follow Lead、声ごとの Attack、Harmony Formant Shift（-5 〜 +5 半音）
- カーブエディター上にハーモニートレースをオーバーレイ

### カーブエディター＆ビジュアライザー

- ポイントのドラッグ、スケール/グリッドへのスナップ、コピー/ペースト、Undo/Redo が可能なグラフィックピッチカーブエディター
- 入力/出力/ハーモニートレース付きリアルタイムピッチ可視化
- 音符の自動ハイライト付きピアノキーボード
- 波形オーバーレイ（Line、Mirror または Spectral 表示）
- PNG エクスポート（2 倍解像度）

### ARA2 統合

- ARA2 サポート — DAW タイムラインからキー、スケール、拍子を読み取ります
- 拍子に敏感な小節ルーラーと自動スクロール
- マルチ拍子対応（プロジェクト中盤の拍子変更）
- DAW タイムラインに同期した波形オーバーレイ

> ARA2 はプラグインを DAW タイムライン（キー/スケール、拍子、プレイヘッド、波形）に同期させます。OpenVoxTuner はあくまで**リアルタイムエフェクト**であり、専用ピッチエディターのようなノート単位のオフライン編集は提供しません。

### A/B 比較とモーフィング

- **A/B スロット** — 2 つの完全なプラグイン状態を保存・呼び出し
- **モーフスライダー** — A と B の間を連続的に補間（全パラメーターがスムーズに補間）
- 状態はセッション間で保持

### その他

- **ガイドツアー** — 初回起動時の5ステップのオンボーディングツアー（歯車メニューのインターフェースサブメニューから再生可能）、さらにA/Bとモーフ、エフェクトとセンド、高度なチューニング、ハーモニーブロック、ライブビジュアライザの上級ガイドを6言語で提供します
- MIDI ノート出力（検出されたピッチから生成）
- MIDI ターゲット（受信 MIDI が補正ピッチを制御）
- カードベースのギャラリー UI によるカーブプリセット
- グローバル Undo/Redo（全パラメーターを自動化可能）
- ダーク/ライトテーマ
- ステレオ処理、低レイテンシ PSOLA ピッチシフト
- 内部 120 BPM トランスポート付きスタンドアロンモード

## なぜ OpenVoxTuner なのか

- **設計によるオープンソース** — DSP、UI、プリセットロジックのすべての行が公開されています。ブラックボックスもテレメトリも機能のペイウォールもなし。あなたの声がどう処理されるかを正確に読むことができます。
- **自由のための AGPLv3** — ライセンスはプロジェクトが自由かつオープンであり続けることを保証します。誰もが（商用含め）利用でき、改善はコミュニティと共有されなければなりません。
- **ネイティブ ARA2** — キー、スケール、拍子が DAW プロジェクトから直接読み取られるため、手動設定なしでアレンジメントに追従します。
- **本物の歌声のために設計** — YIN ピッチ検出、フォルマント保持 PSOLA、グラフィカルなカーブエディターは、単なるコンセプト実証デモではなく、歌の演技のニュアンスに合わせて調整されています。

### AI 支援開発

OpenVoxTuner は開発を加速するために AI コーディングアシスタントを使用していますが、常に厳格な人間の監督下です。すべてのコード行はレビュー・テストされ、コミュニティの監査に完全に開かれています。未検証の AI 生成コードはマージされません。

## リポジトリ構造

```text
.
├─ Source/
│  ├─ dsp/                        # DSP モジュール
│  │  ├─ IPitchDetector.h         # ピッチ検出器の抽象インターフェース
│  │  ├─ YinPitchDetector.*       # YIN アルゴリズム（現役）
│  │  ├─ ScaleQuantizer.*         # スケール量子化エンジン
│  │  ├─ PitchShifter.*           # PSOLA ピッチシフター
│  │  ├─ RetargetEnvelope.*       # スピードエンベロープ平滑化
│  │  ├─ FormantPreserver.*       # フォルマント補償フィルター
│  │  ├─ NoiseGate.h              # 入力ノイズゲート（RMS、ヒステリシス）
│  │  ├─ PitchCurve.*             # カーブデータモデル
│  │  ├─ PresetMorpher.h          # A/B モーフィングエンジン
│  │  ├─ HarmonyEngine.*          # ハーモニー合成エンジン
│  │  ├─ PitchDetector.*          # オリジナル YIN リファレンス（未コンパイル）
│  │  └─ NoteUtils.h / IPitchShifter.h
│  ├─ ui/                         # UI コンポーネント
│  │  ├─ PitchCurveEditor.*       # カーブエディターコンポーネント
│  │  ├─ PitchVisualizer.*        # ピッチ可視化
│  │  ├─ PianoKeyboard.*          # ピアノウィジェット
│  │  ├─ ScaleKeyboardComponent.* # スケールキーボード表示
│  │  ├─ ScrollMetricsLog.h            # ScrollMetrics ログライン用ヘルパー (#225)
│  │  ├─ OVTTheme.h               # テーマカラーと共有波形レンダラー
│  │  ├─ OVTFonts.h               # フォントヘルパー
│  │  └─ OVTLanguages.h           # 多言語翻訳
│  ├─ external/presonus/          # PreSonus 拡張（Studio One）
│  ├─ resources/                  # バイナリリソース（BuildInfo.h.in）
│  ├─ PluginProcessor.*           # メインオーディオプロセッサー
│  └─ PluginEditor.* （PluginEditor*.cpp に分割）              # メインエディター UI
├─ scripts/                       # ビルド・開発スクリプト
│  ├─ build.ps1                   # Windows ビルド
│  ├─ build_installer.ps1         # Windows インストーラー（Inno Setup）
│  ├─ build_macos_vst3.sh         # macOS VST3 ビルド
│  ├─ build_macos_au.sh           # macOS AU ビルド
│  ├─ build_macos_pkg.sh          # macOS .pkg インストーラー
│  ├─ build_macos.sh              # macOS ユニバーサルビルド
│  └─ ...（インストール、シンボリックリンク、リリースヘルパー）
├─ test/                          # 単体テスト（Catch2）
│  ├─ Main.cpp
│  └─ dsp/                        # モジュールごとのテストスイート
├─ docs/                        # ドキュメント
│  ├─ releases/                   # リリースノート（latest.json、v0.1.1.md）
│  ├─ architecture.md
│  ├─ default-parameters.md
│  └─ ...
├─ installer/                     # Windows インストーラーリソース
│  └─ OpenVoxTuner.iss            # Inno Setup スクリプト
├─ .github/                       # CI/CD と Issue テンプレート
│  ├─ workflows/                  # GitHub Actions（CI、リリース）
│  └─ ISSUE_TEMPLATE/             # Bug report / Feature request
├─ assets/                        # バイナリリソース
│  └─ icon.png
├─ external/ARA_SDK/              # Celemony ARA SDK（v2.2、submodule）
├─ CMakeLists.txt
├─ README.md
├─ LICENSE
├─ docs/implementation-roadmap.md
├─ .gitignore
├─ .gitattributes
└─ .gitmodules
```

## ライセンス

OpenVoxTuner は [AGPLv3](../LICENSE) ライセンスの下で**すべての人に無料**です — ミュージシャン、プロデューサー、スタジオ、教育者。商用利用の制限はありません。

### サードパーティライセンス

| ライブラリ | ライセンス | 互換性 |
|---------|---------|--------------|
| JUCE 8 | AGPLv3 | 同一ライセンス |
| ARA SDK | Apache 2.0 | 完全互換 |
| PreSonus 拡張 | Public Domain | 完全互換 |
| Catch2（テスト） | Boost (BSL-1.0) | 完全互換 |

すべてのサードパーティライセンスは AGPLv3 と互換性があります。

### AGPLv3 があなたに意味するもの

| あなたは... | 無料？ | 義務？ |
|---|---|---|
| ミュージシャン / プロデューサー | はい | なし — ただ音楽を作るだけ |
| スタジオ（ミックス、マスタリング、制作） | はい | なし — プラグインをツールとして使用 |
| 教育者 / 学生 | はい | なし |
| 開発者（改変して再配布） | はい | 改変したソースを AGPLv3 で共有する義務 |
| 企業（クローズドソース製品へのフォーク） | いいえ | 商用ライセンスが必要 |

> 実際には、OpenVoxTuner を音楽制作（プロ利用含む）に使う分には、AGPLv3 ライセンスは義務なく完全に無料です。

### プロジェクトを支援する

OpenVoxTuner はすべての人に無料です。OpenVoxTuner があなたの時間を節約したり音楽を助けたりするなら、プロジェクトを支援することを検討してください — 小さな寄付でも大きな違いになります。

| ティア | プラットフォーム | 価格 | 特典 |
|------|----------|-------|----------|
| **無料** | — | 0 € | 全機能のプラグイン |
| **Buy me a coffee** | [Ko-fi](https://ko-fi.com/) | 単発 | ささやかな感謝 ❤️ |
| **Sponsor** | [GitHub Sponsors](https://github.com/sponsors/) | 月額 | 継続的な開発の支援 |
| **Supporter** | Patreon | 近日公開 | プライベート Discord + 今後の機能への投票 |
| **Gold** | Patreon | 近日公開 | Supporter のすべての特典 + 先行アクセス / ベータビルド + クレジット記載 |

すべての貢献が、プロジェクトを生かしすべての人に無料で提供し続ける助けになります。

### 開発者ライセンス

開発者や企業が OpenVoxTuner を AGPLv3 のコピーレフト義務なしで**クローズドソース製品**に統合したい場合のために、商用ライセンスが用意されています。

**付与されるもの：**
- 独自のソフトウェア内で OpenVoxTuner の DSP、UI コンポーネント、アルゴリズムを利用する許可
- コピーレフトの義務なし — ソースコードを公開する義務は**ありません**
- 派生版を AGPLv3 で公開する要件なし

**含まれるもの：**
- 優先的なメールサポート
- オプションのカスタム機能と DSP コンサルティング
- 購入したバージョンの永久ライセンス（ティアに応じたアップデート）

**連絡先：** GitHub で Issue を開いてください。

## コントリビュート

コントリビュートを歓迎します！次の方法で協力できます：

- バグの修正
- DSP アルゴリズムの改善
- 翻訳の追加
- UI の改善
- ドキュメントの執筆
- DAW 互換性のテスト

詳細は [CONTRIBUTING.md](../CONTRIBUTING.md) を参照。

### AI 生成コードのレビュー

OpenVoxTuner の一部は AI コーディングエージェントの助けを借りて記述されていますが、常に人間の監督下です。すべてのコードはマージ前にレビューされ、コミュニティのプルリクエストは AI 支援セクションの監査・改善・置換のために大歓迎です。

## ビルド

### Windows（Visual Studio）

前提条件：
- Visual Studio 2022
- CMake >= 3.22
- JUCE 8（CMake のデフォルトパス：`C:/JUCE`）
- Git LFS（バイナリリソース用）

```powershell
# Debug ビルド
.\scripts\build.ps1 -Configuration Debug

# Release ビルド
.\scripts\build.ps1 -Configuration Release

# Windows インストーラーをビルド（Inno Setup が必要）
.\scripts\build_installer.ps1
```

### macOS（VST3 / AU / pkg）

前提条件：

```bash
xcode-select --install
brew install cmake ninja
```

VST3 をビルド：

```bash
./scripts/build_macos_vst3.sh --juce-path ~/dev/JUCE --install
```

AU をビルド：

```bash
./scripts/build_macos_au.sh --juce-path ~/dev/JUCE --install
```

macOS の `.pkg` インストーラーをビルド。公式リリースは **署名・公証済み** のインストーラーで **VST3 + AU + Standalone** を配信します：

```bash
./scripts/build_macos_pkg.sh --juce-path ~/dev/JUCE --formats VST3,AU,STANDALONE
```

AU なしの小さいインストーラーをビルドするには、`--formats` を上書きします（例：`VST3,STANDALONE`）。

詳細なビルドガイド：
- [docs/MACOS_VST3_BUILD_GUIDE.md](../docs/MACOS_VST3_BUILD_GUIDE.md)
- [docs/MACOS_AU_AND_INSTALLER_GUIDE.md](../docs/MACOS_AU_AND_INSTALLER_GUIDE.md)

## フォーマット

| フォーマット | Windows | macOS |
|----------|---------|-------|
| VST3     | ✅      | ✅    |
| AU       | —       | ✅    |
| Standalone | ✅    | ✅    |
| ARA2     | ✅      | ✅    |

## ドキュメント

- [ウェブサイト](https://openvoxtuner.eiffelbs.ovh) — 機能概要とダウンロードリンクのランディングページ
- [オンラインドキュメント](https://ovtdocs.eiffelbs.ovh) — 完全なドキュメント (MkDocs Material)
- [docs/architecture.md](../docs/architecture.md) — ソフトウェアアーキテクチャの概要
- [docs/default-parameters.md](../docs/default-parameters.md) — すべてのプラグインパラメーターのリファレンス
- [docs/implementation-roadmap.md](../docs/implementation-roadmap.md) — 機能ロードマップ
- [docs/ARA_Specifications.md](../docs/ARA_Specifications.md) — ARA2 サポートの技術仕様
- [docs/deployment-and-packaging-guide.md](../docs/deployment-and-packaging-guide.md) — リリースワークフロー
- [docs/GITHUB_SETUP_AND_RELEASE.md](../docs/GITHUB_SETUP_AND_RELEASE.md) — GitHub リポジトリのセットアップ
- [docs/MACOS_VST3_BUILD_GUIDE.md](../docs/MACOS_VST3_BUILD_GUIDE.md) — macOS VST3 ビルドガイド
- [docs/MACOS_AU_AND_INSTALLER_GUIDE.md](../docs/MACOS_AU_AND_INSTALLER_GUIDE.md) — macOS AU + インストーラーガイド
- [docs/preset-morphing-technical-strategy.md](../docs/preset-morphing-technical-strategy.md) — A/B プリセットモーフィング戦略
- [docs/releases/v0.1.1.md](../docs/releases/v0.1.1.md) — リリースノート

## ライセンス

[LICENSE](../LICENSE) を参照。

## Issue 報告

GitHub の Issue テンプレートを使用してください：
- [Bug report](../.github/ISSUE_TEMPLATE/bug_report.md)
- [Feature request](../.github/ISSUE_TEMPLATE/feature_request.md)

## スター履歴

<a href="https://star-history.com/#EiffelBS/OpenVoxTuner&type=date">
  <picture>
    <source media="(prefers-color-scheme: dark)" srcset="https://api.star-history.com/svg?repos=EiffelBS/OpenVoxTuner&type=date&theme=dark" />
    <source media="(prefers-color-scheme: light)" srcset="https://api.star-history.com/svg?repos=EiffelBS/OpenVoxTuner&type=date" />
    <img alt="Star History Chart" src="https://api.star-history.com/svg?repos=EiffelBS/OpenVoxTuner&type=date" width="100%" />
  </picture>
</a>
