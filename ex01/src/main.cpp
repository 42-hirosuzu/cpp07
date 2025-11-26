/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: antigravity <antigravity@student.42.fr>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 04:25:00 by antigravity       #+#    #+#             */
/*   Updated: 2025/11/25 04:25:00 by antigravity      ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <string>
#include "iter.hpp"

// -----------------------------------------------------------------------------
// Helper Functions & Functors
// -----------------------------------------------------------------------------

// 1. 通常の関数: 値を出力する (const T& で受けるので const/非const 両対応)
template <typename T>
void printElement(const T& x) {
    std::cout << x << " ";
}

// 2. 通常の関数: 値を2倍にする (T& で受けるので 非const 配列専用)
void doubleInt(int& n) {
    n *= 2;
}

// 3. 関数テンプレート: 値を出力して改行 (const T& 対応)
template <typename T>
void printWithNewline(const T& x) {
    std::cout << "[" << x << "]" << std::endl;
}

// -----------------------------------------------------------------------------
// Main Test
// -----------------------------------------------------------------------------

int main() {
    std::cout << "=== Test 1: Int Array (Non-const) ===" << std::endl;
    {
        int arr[] = {1, 2, 3, 4, 5};
        size_t len = sizeof(arr) / sizeof(arr[0]);

        std::cout << "Original: ";
        ::iter(arr, len, printElement<int>);
        std::cout << std::endl;

        std::cout << "Applying doubleInt..." << std::endl;
        ::iter(arr, len, doubleInt);

        std::cout << "Modified: ";
        ::iter(arr, len, printElement<int>);
        std::cout << std::endl;
    }
    std::cout << std::endl;

    std::cout << "=== Test 2: Int Array (Const) ===" << std::endl;
    {
        const int arr[] = {10, 20, 30};
        size_t len = sizeof(arr) / sizeof(arr[0]);

        std::cout << "Const Array: ";
        // doubleInt は int& を要求するため、const int配列には渡せない（コンパイルエラーになるべき）
        // ::iter(arr, len, doubleInt); // Uncomment to verify compile error
        ::iter(arr, len, printElement<int>);
        std::cout << std::endl;
    }
    std::cout << std::endl;

    std::cout << "=== Test 3: String Array (Non-const) ===" << std::endl;
    {
        std::string arr[] = {"Hello", "World", "42", "Tokyo"};
        size_t len = sizeof(arr) / sizeof(arr[0]);

        std::cout << "Strings: ";
        ::iter(arr, len, printElement<std::string>);
        std::cout << std::endl;
    }
    std::cout << std::endl;

    std::cout << "=== Test 4: String Array (Const) with Template Instantiation ===" << std::endl;
    {
        const std::string arr[] = {"Const", "String", "Array"};
        size_t len = sizeof(arr) / sizeof(arr[0]);

        std::cout << "Printing with brackets:" << std::endl;
        ::iter(arr, len, printWithNewline<std::string>);
    }
    std::cout << std::endl;

    std::cout << "=== Test 5: Empty Array ===" << std::endl;
    {
        int* arr = NULL;
        ::iter(arr, 0, printElement<int>);
        std::cout << "(Should print nothing above)" << std::endl;
    }

    return 0;
}
