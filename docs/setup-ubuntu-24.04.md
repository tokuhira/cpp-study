# C++学習環境のセットアップメモ（WSL / Ubuntu 24.04）

作業日: 2026-12-18

g++ のデフォルトを 13.3.0 から 14.2.0 に上げ、C++23 を使えるようにした。13 も残してある。

## 行った設定

### 1. g++-14 の導入

Ubuntu 標準の universe リポジトリから入れた（PPA は不要）。

```bash
sudo apt update && sudo apt install gcc-14 g++-14
```

### 2. デフォルトを 14 に切り替え

`update-alternatives` に 13（優先度 130）と 14（優先度 140）を登録した。
g++ や gcov などは gcc の slave なので、gcc を切り替えると一緒に変わる。

```bash
for v in 13 14; do
  sudo update-alternatives --install /usr/bin/gcc gcc /usr/bin/gcc-$v ${v}0 \
    --slave /usr/bin/g++ g++ /usr/bin/g++-$v \
    --slave /usr/bin/gcov gcov /usr/bin/gcov-$v \
    --slave /usr/bin/gcc-ar gcc-ar /usr/bin/gcc-ar-$v \
    --slave /usr/bin/gcc-nm gcc-nm /usr/bin/gcc-nm-$v \
    --slave /usr/bin/gcc-ranlib gcc-ranlib /usr/bin/gcc-ranlib-$v
done
```

- `cc` / `c++` はもともと `/usr/bin/gcc` と `/usr/bin/g++` を指しているので、設定しなくても 14 になる。
- 状態は `update-alternatives --display gcc` で確認する。`--display g++` は slave なので「no alternatives」と出るのが正常。

### 3. VS Code

- WSL 側に Microsoft C/C++ 拡張（`ms-vscode.cpptools`）を入れた。
- `.vscode/settings.json`（ワークスペース設定）に次を書いた。ユーザー設定は Windows 側と共有なので使っていない。

```json
{
  "C_Cpp.default.configurationProvider": "ms-vscode.cmake-tools",
  "C_Cpp.default.compilerPath": "/usr/bin/g++-14",
  "C_Cpp.default.cppStandard": "c++23"
}
```

- `configurationProvider` を指定すると、補完も CMake と同じ設定（コンパイラ、規格、警告）で動く。指定しないと「Configure IntelliSense」の警告（`!`）が出る。
- CMake Tools 拡張（次の項）を入れたら、`Ctrl+Shift+P` から次の 2 つを実行する。
  1. 「CMake: Select a Kit」で「GCC 14.2.0」を選ぶ
  2. 「CMake: Configure」

### 4. CMake

CMake 3.28.3 と、WSL 側の CMake Tools 拡張を入れた。

```bash
sudo apt install cmake
code --install-extension ms-vscode.cmake-tools
```

`c++` が 14 を指しているので、CMake も g++ 14 を使う。共通の設定はフォルダ直下の `CMakeLists.txt` に書いた。

- C++23 を使う（GNU 拡張は使わない）
- 警告を出す（`-Wall -Wextra`）
- `build/compile_commands.json` を出力する

プログラムを増やすときは、サブディレクトリに `CMakeLists.txt` を置き、直下の `CMakeLists.txt` に `add_subdirectory(...)` を足す。

### 動作確認

フォルダの直下で実行する。1 行目に g++ のバージョンが出る。

```bash
cmake -B build
cmake --build build
./build/setup/hello23
```

## 戻し方

### 一時的に 13 を使う

```bash
sudo update-alternatives --set gcc /usr/bin/gcc-13   # 13 にする
sudo update-alternatives --auto gcc                  # 14 に戻す
```

1 回だけなら、`g++-13` と直接打てばよい。

### 完全に元に戻す

上から順に実行する。1 行目で `/usr/bin/gcc` と `/usr/bin/g++` のリンクも消えるため、2 行目は省略できない。

```bash
sudo update-alternatives --remove-all gcc
sudo apt install --reinstall gcc g++
sudo apt remove --autoremove gcc-14 g++-14
```

CMake も消す場合:

```bash
sudo apt remove --autoremove cmake
code --uninstall-extension ms-vscode.cmake-tools   # WSL のターミナルで実行
```

VS Code の設定も戻す場合:

```bash
code --uninstall-extension ms-vscode.cpptools   # WSL のターミナルで実行
rm .vscode/settings.json                        # このフォルダの直下で実行
```

## 困ったとき

- **`g++ --version` が 13 に戻っていた:** `apt upgrade` で `gcc` や `g++` パッケージが更新されると、リンクが上書きされることがある。「2. デフォルトを 14 に切り替え」のコマンドをもう一度実行する。
- **13 と 14 を切り替えたあとの CMake:** 前のコンパイラの検出結果とビルド済みファイルが `build` に残る。`cmake --fresh -B build` で構成し直してからビルドする。
- **ビルドは通るのに VS Code で赤線が出る:** C/C++ 拡張は g++ とは別の解析エンジンを使うので、新しい C++23 の機能では誤検出することがある。ビルド結果のほうを信じる。`setup/hello23.cpp` では、`views::enumerate` のループ内の `std::println` に赤線が出る（C/C++ 拡張 1.35.6 で確認）。
