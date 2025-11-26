#ifndef ARRAY_HPP
#define ARRAY_HPP

#include <exception>
#include <cstddef> // for size_t, NULL

/**
 * @brief Array class template
 * 
 * Implements a fixed-size array with automatic memory management.
 * Adheres to C++98 standard and Orthodox Canonical Form.
 * 
 * @tparam T Type of elements contained in the array.
 */
template <typename T>
class Array {
public:
    /**
     * @brief Default Constructor
     * Creates an empty array of size 0.
     */
    Array() : _array(NULL), _size(0) {
        // 空の配列を作成します。内部ポインタはNULL、サイズは0です。
    }

    /**
     * @brief Parameterized Constructor
     * Creates an array of n elements.
     * 
     * @param n Number of elements to allocate.
     * 
     * @note
     * Uses `new T[n]()` for allocation.
     * The `()` ensures "value initialization":
     * - For class types, the default constructor is called.
     * - For non-class types (like int), they are zero-initialized.
     * This prevents indeterminate values for primitive types, which is safer 
     * than strict "default initialization" (`new T[n]`) while satisfying the requirement.
     * 
     * メモリ確保には `new[]` を使用することが必須要件です。
     * 予防的なメモリ確保（capacity > size）は行いません。
     */
    explicit Array(unsigned int n) : _array(NULL), _size(n) {
        if (n > 0) {
            _array = new T[n]();
        }
    }

    /**
     * @brief Copy Constructor
     * Creates a deep copy of the given array.
     * 
     * @param other The array to copy from.
     * 
     * @note
     * Performs a deep copy: allocates new memory and copies each element.
     * Modifications to the new array will not affect the original.
     * 
     * ディープコピーの実装：
     * 新たにメモリを確保し、要素を一つずつコピーします。
     * これにより、コピー先での変更がコピー元に影響しないことを保証します。
     */
    Array(const Array& other) : _array(NULL), _size(0) {
        if (other._size > 0) {
            _array = new T[other._size]();
            _size = other._size;
            for (unsigned int i = 0; i < _size; ++i) {
                _array[i] = other._array[i];
            }
        }
    }

    /**
     * @brief Assignment Operator
     * Replaces the contents with a copy of the contents of other.
     * 
     * @param rhs The array to copy from.
     * @return Reference to this array.
     * 
     * @note
     * Implements strong exception safety guarantee where possible.
     * 1. Check for self-assignment.
     * 2. Allocate new memory first (if allocation fails, *this is left unchanged).
     * 3. Copy elements.
     * 4. Delete old memory.
     * 5. Update members.
     * 
     * 代入演算子の安全性：
     * 1. 自己代入チェック（this != &rhs）を行います。
     * 2. 例外安全性のため、先に新しいメモリを確保してから古いメモリを解放します。
     *    (newが失敗した場合、オブジェクトは破壊されず元の状態を保ちます)
     */
    Array& operator=(const Array& rhs) {
        if (this != &rhs) {
            T* newArray = NULL;
            if (rhs._size > 0) {
                newArray = new T[rhs._size]();
                for (unsigned int i = 0; i < rhs._size; ++i) {
                    newArray[i] = rhs._array[i];
                }
            }
            delete[] _array;
            _array = newArray;
            _size = rhs._size;
        }
        return *this;
    }

    /**
     * @brief Destructor
     * Cleans up allocated memory.
     * 
     * @note
     * Must use `delete[]` matching the `new[]` used in constructors.
     */
    ~Array() {
        delete[] _array;
    }

    /**
     * @brief Subscript Operator (Read/Write)
     * Provides access to elements.
     * 
     * @param i Index of the element.
     * @return Reference to the element.
     * @throws std::exception if index is out of bounds.
     * 
     * 範囲外アクセス例外：
     * インデックスがサイズ以上の場合、std::exceptionを投げます。
     * これにより未確保領域へのアクセスを防ぎます。
     */
    T& operator[](unsigned int i) {
        if (i >= _size) {
            throw std::exception();
        }
        return _array[i];
    }

    /**
     * @brief Subscript Operator (Read-only)
     * Provides const access to elements for const Array objects.
     * 
     * @param i Index of the element.
     * @return Const reference to the element.
     * @throws std::exception if index is out of bounds.
     * 
     * const版の実装：
     * constなArrayインスタンスからも読み取りアクセスができるようにします。
     */
    const T& operator[](unsigned int i) const {
        if (i >= _size) {
            throw std::exception();
        }
        return _array[i];
    }

    /**
     * @brief Size Accessor
     * Returns the number of elements.
     * 
     * @return Number of elements.
     * 
     * 副作用なし（const）で要素数を返します。
     */
    unsigned int size() const {
        return _size;
    }

private:
    T*              _array;
    unsigned int    _size;
};

#endif
