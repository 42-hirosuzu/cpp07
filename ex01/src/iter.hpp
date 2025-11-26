/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   iter.hpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: antigravity <antigravity@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 04:24:00 by antigravity       #+#    #+#             */
/*   Updated: 2025/11/25 04:24:00 by antigravity      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ITER_HPP
#define ITER_HPP

#include <cstddef> // for size_t

/**
 * @brief 配列の各要素に対して関数を適用する関数テンプレート
 *
 * [設計意図と解説]
 * 1. テンプレート引数について
 *    - typename T: 配列の要素型。
 *      const int* が渡された場合、T は const int と推論されます。
 *      int* が渡された場合、T は int と推論されます。
 *      これにより、const配列と非const配列の両方に単一の定義で対応可能です。
 *    - typename F: 適用する関数の型。
 *      関数ポインタ、関数オブジェクト（ファンクタ）、
 *      または関数テンプレートの実体化を受け取ることができます。
 *
 * 2. 引数について
 *    - T* address: 配列の先頭アドレス。
 *    - size_t length: 配列の要素数。
 *    - F func: 各要素に適用する関数または関数オブジェクト。
 *      func(address[i]) の形で呼び出せる必要があります。
 *
 * 3. const安全性 (Const Correctness)
 *    - 配列が const T* の場合、address[i] は const T& となり、
 *      func も const T& を引数に取るものが要求されます。
 *    - 配列が T* (非const) の場合、address[i] は T& となり、
 *      func は T& (変更可能) または const T& (読み取りのみ) の
 *      どちらでも受け取ることができます。
 *    - この設計により、型安全性とconst安全性がコンパイル時に保証されます。
 *
 * 4. ヘッダ実装の理由
 *    - C++のテンプレートは、コンパイル時に実体化（instantiation）される必要があります。
 *    - そのため、宣言と定義の両方が翻訳単位（.cpp）から見える状態、
 *      つまりヘッダファイルにある必要があります。
 *
 * 5. C++98準拠
 *    - <algorithm> や <iterator> などのSTLヘッダを使用せず、
 *      単純なループで実装しています。
 *    - using namespace を使用せず、グローバル名前空間を汚染しません。
 */
template <typename T, typename F>
void iter(T* address, size_t length, F func) {
    if (address == NULL) {
        return;
    }
    for (size_t i = 0; i < length; ++i) {
        func(address[i]);
    }
}

#endif // ITER_HPP
