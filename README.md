# C開発環境サンプル (Meson + Conan)

GCCを使用したWindows環境でのモダンなC言語開発環境のサンプルプロジェクトです。MesonビルドシステムとConanパッケージマネージャーを組み合わせています。

## 🚀 特徴

- **ビルドシステム**: Meson 1.9.0
- **パッケージマネージャー**: Conan 2.19.1  
- **コンパイラー**: GCC 13.2.0 (MinGW-W64)
- **JSON処理**: cJSON ライブラリ
- **テスト**: 組み込み単体テスト

## 📁 プロジェクト構造

```
C-dev-Meson-Conan/
├── src/
│   └── main.c           # メインプログラム（JSON解析サンプル）
├── include/             # ヘッダーファイル用ディレクトリ
├── tests/
│   └── test_main.c      # 単体テストファイル
├── build/               # ビルド成果物（自動生成）
├── conanfile.txt        # Conan依存関係定義
├── conanprofile         # GCC用Conanプロファイル
├── meson.build          # Mesonビルド設定
├── .gitignore          # Git除外設定
├── test_results.md      # テスト結果サマリー
└── README.md           # このファイル
```

## 🛠️ 必要環境

- Python 3.13+
- GCC (MinGW-W64推奨)
- Git

## ⚡ クイックスタート

### 1. 初回セットアップ

```bash
# 1. Conan & Mesonインストール
pip install conan meson

# 2. 依存関係インストール
/c/your-path/AppData/Roaming/Python/Python313/Scripts/conan.exe install . --output-folder=build --build=missing --profile=conanprofile

# 3. ビルド設定
/c/your-path/AppData/Roaming/Python/Python313/Scripts/meson.exe setup build --native-file build/conan_meson_native.ini
```

### 2. ビルド & 実行

```bash
# ビルド
/c/your-path/AppData/Roaming/Python/Python313/Scripts/meson.exe compile -C build

# 実行
./build/main.exe

# テスト実行
/c/your-path/AppData/Roaming/Python/Python313/Scripts/meson.exe test -C build
```

## 📋 実行例

### メインプログラム
```
=== C Development Sample with Meson and Conan ===

Project Name: Sample Project
Version: 1.0.0
Features:
  - JSON parsing
  - Meson build system
  - Conan package management

Build system: Meson
Package manager: Conan
JSON library: cJSON
```

### テスト結果
```
1/1 basic test OK              0.01s

Ok:                1   
Fail:              0
```

## 🔧 開発コマンド

```bash
# 依存関係の追加（conanfile.txtを編集後）
conan install . --output-folder=build --build=missing --profile=conanprofile

# デバッグビルド
meson configure build --buildtype=debug
meson compile -C build

# リリースビルド
meson configure build --buildtype=release
meson compile -C build

# テスト詳細実行
meson test -C build --verbose

# クリーンビルド
rm -rf build
```

## 📚 依存関係

- **cjson/1.7.18**: 軽量JSONパーサーライブラリ

## 🧪 テスト内容

1. **JSON解析テスト**: 基本的なJSON文字列の解析機能
2. **JSON配列テスト**: 配列要素の読み取り・サイズ取得機能

## 📝 コード例

### JSON解析 (src/main.c)
```c
cJSON *json = cJSON_Parse(json_string);
cJSON *name = cJSON_GetObjectItemCaseSensitive(json, "name");
if (cJSON_IsString(name) && (name->valuestring != NULL)) {
    printf("Project Name: %s\\n", name->valuestring);
}
```

## 🗂️ 新しいライブラリの追加方法

1. `conanfile.txt`の`[requires]`セクションに追加:
   ```
   [requires]
   cjson/1.7.18
   新しいライブラリ名/バージョン
   ```

2. `meson.build`で依存関係を宣言:
   ```meson
   new_lib_dep = dependency('新しいライブラリ名', method: 'cmake', required: true)
   ```

3. 実行ファイルに依存関係を追加:
   ```meson
   executable('main', main_sources,
     dependencies : [cjson_dep, new_lib_dep],
     # ...
   )
   ```

## 🐛 トラブルシューティング

### よくある問題

1. **pkg-configが見つからない場合**
   - meson.buildでCMakeメソッドを使用: `dependency('library', method: 'cmake')`

2. **コンパイラーが見つからない場合**  
   - GCCのパスが通っているか確認
   - conanprofileのcompiler設定を確認

3. **依存関係のビルドエラー**
   - `--build=missing`オプションでConanに自動ビルドさせる

## 📄 ライセンス

このサンプルプロジェクトは学習・参考用途で自由に使用できます。

## 🤝 コントリビューション

改善提案やバグ報告は歓迎です！

---

*Windows + GCC + Meson + Conanでモダンな C言語開発を楽しもう！* 🎯