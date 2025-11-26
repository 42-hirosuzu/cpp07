---
trigger: always_on
---

# Workspace Rules — 42 C++ Module 07 (Templates)

## Project Snapshot
- Goal: C++ Module 07 の ex00〜ex02 を、subjectの必須要件とC++98制約を満たして実装・検証する。
- Priority: 仕様準拠 > コンパイル通過 > 出力一致 > 可読性。
- Learning mode: ユーザーの理解を伴う解法を優先。いきなり完成コード丸投げはしない。

## Fixed Constraints (must follow)
### Language / Compiler
- C++98準拠。`c++ -Wall -Wextra -Werror -std=c++98` で通ること。:contentReference[oaicite:2]{index=2}
- C++11以降やBoostは禁止。:contentReference[oaicite:3]{index=3}

### Allowed / Forbidden
- 禁止関数: `printf*`, `alloc*`, `free`（使うと0点）。:contentReference[oaicite:4]{index=4} :contentReference[oaicite:5]{index=5}
- `using namespace <ns>` と `friend` は、明示許可がない限り禁止（-42）。:contentReference[oaicite:6]{index=6} :contentReference[oaicite:7]{index=7}
- STLは Module 08/09 まで禁止：
  - **コンテナ禁止**（vector/list/map/set…）
  - **<algorithm>系禁止**  
  つまり `<vector> <list> <map> <set> <algorithm>` 等は使わない。:contentReference[oaicite:8]{index=8} :contentReference[oaicite:9]{index=9}
- `std::string`, `<iostream>`, `<sstream>`, `<exception>`, `<cstdlib>`, `<ctime>` 等の基礎標準はOK。

### Design Requirements
- Module 02〜09と同様、**O.C.F（Orthodox Canonical Form）必須**（subjectで例外が書かれてない限り）。:contentReference[oaicite:10]{index=10} :contentReference[oaicite:11]{index=11}
- newしたらリーク厳禁。二重deleteや未確保アクセス禁止。:contentReference[oaicite:12]{index=12}
- **テンプレート関数/クラスの実装はヘッダ側に置く（または.tppをヘッダからinclude）**。  
  ※テンプレ以外の実装をヘッダに書くのは禁止。:contentReference[oaicite:13]{index=13}
- 各ヘッダは単独インクルードでコンパイルできるように依存includeする。include guards必須。:contentReference[oaicite:14]{index=14}

### Formatting / Naming
- ディレクトリ: `ex00/ ex01/ ex02/`
- ファイル名/クラス名はsubject指定に完全一致。
- 出力は標準出力、行末改行。:contentReference[oaicite:15]{index=15}

## Exercise-specific Requirements

### ex00 — Start with a few functions
Files: `whatever.{hpp,h}`, `main.cpp`, `Makefile`.
Implement **関数テンプレート**:
- `swap(T&, T&)`：2値交換、戻り値なし。
- `min(const T&, const T&)`：小さい方、同値なら**2つ目**を返す。
- `max(const T&, const T&)`：大きい方、同値なら**2つ目**を返す。:contentReference[oaicite:16]{index=16}
Rules:
- 3つとも**ヘッダに定義（インライン可）**。
- 比較演算子が使える型であることを前提に設計。

### ex01 — Iter
Files: `iter.{hpp,h}`, `main.cpp`, `Makefile`.
Implement **関数テンプレート**:
- `iter(T* array, const size_t len, F func)`  
  - array先頭アドレス、配列長、各要素に適用する関数を受け取る。
  - const/非const要素の両方に対応できる形にする（オーバーロード or テンプレ引数工夫）。:contentReference[oaicite:17]{index=17}
Rules:
- `iter` は戻り値なし。
- 第3引数は通常関数でも、テンプレ関数の実体化でもOK。

### ex02 — Array
Files: `Array.{hpp,h}`, optional `Array.tpp`, `main.cpp`, `Makefile`.
Implement **クラス・テンプレート Array<T>**:
- デフォルト構築：空配列。
- `Array<unsigned int n>` 構築：n要素を**デフォルト初期化**した配列。
- コピー構築と代入：**ディープコピー**（片方変更が他方に影響しない）。:contentReference[oaicite:18]{index=18}
- メモリ確保は **必ず `new[]`**。予防的先行確保禁止。未確保アクセス禁止。:contentReference[oaicite:19]{index=19}
- `operator[]`：
  - 範囲外アクセスは `std::exception` を投げる。
- `size() const`：要素数を返す。状態変更しない。:contentReference[oaicite:20]{index=20}

## Agent Behavior (how Antigravity should help)
- まずsubject上の要件を10行以内で再確認 → 方針 → 実装 → テストの順に提示。
- STL禁止・C++98禁止事項に触れそうなら、先に注意喚起。
- 実装は最小差分で。必要な追加ファイルはOKだが、必須ファイルは必ず提出対象に含める。
- ユーザーが考えた案/コードがある場合：
  1) 仕様的にOK/NGを明言
  2) NGなら最小修正案
  3) なぜそうするか（防衛での説明含む）
- 42のAI方針に従い、**理由と理解を伴う支援**を優先する。:contentReference[oaicite:21]{index=21}

## Commands / Validation
- Build: `make`
- Rebuild: `make re`
- 必須チェック:
  - `-Wall -Wextra -Werror -std=c++98` で全exが通る
  - STL/using namespace/friend/printf系が入っていない
  - mainで十分なテストがあり、subjectの想定出力と一致

## Definition of Done
- subjectの制約を全満たし。
- ex00/01はテンプレ実装がヘッダ側にありリンクエラーなし。
- ex02は deep copy / new[] / 範囲外例外 / size() const が確認できる。
- 口頭防衛で「なぜテンプレはヘッダ実装か」「const対応の意図」「deep copyの必要性」を説明できる状態。
