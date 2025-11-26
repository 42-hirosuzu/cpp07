#include <iostream>
#include <string>
#include <cstdlib>
#include "Array.hpp"

// Test helper to print title
void printTitle(const std::string& title) {
    std::cout << "\n=== " << title << " ===" << std::endl;
}

// Test helper for const correctness
template <typename T>
void printArrayConst(const Array<T>& arr) {
    std::cout << "Printing const Array (size " << arr.size() << "): ";
    for (unsigned int i = 0; i < arr.size(); ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;
}

int main() {
    try {
        printTitle("Test 1: Empty Array");
        Array<int> emptyArr;
        std::cout << "Size of emptyArr: " << emptyArr.size() << std::endl;
        try {
            std::cout << emptyArr[0] << std::endl;
        } catch (const std::exception& e) {
            std::cout << "Caught expected exception for emptyArr[0]: " << e.what() << std::endl;
        }

        printTitle("Test 2: Array<int>");
        unsigned int n = 5;
        Array<int> intArr(n);
        std::cout << "Size of intArr: " << intArr.size() << std::endl;
        
        // Verify default initialization (should be 0)
        std::cout << "Initial values: ";
        for (unsigned int i = 0; i < intArr.size(); ++i) {
            std::cout << intArr[i] << " ";
        }
        std::cout << std::endl;

        // Modify values
        for (unsigned int i = 0; i < intArr.size(); ++i) {
            intArr[i] = i * 10;
        }
        std::cout << "Modified values: ";
        printArrayConst(intArr);

        printTitle("Test 3: Array<std::string>");
        Array<std::string> strArr(3);
        std::cout << "Initial values (should be empty): ";
        for (unsigned int i = 0; i < strArr.size(); ++i) {
            std::cout << "'" << strArr[i] << "' ";
        }
        std::cout << std::endl;
        
        strArr[0] = "Hello";
        strArr[1] = "42";
        strArr[2] = "Tokyo";
        std::cout << "Modified values: ";
        printArrayConst(strArr);

        printTitle("Test 4: Deep Copy (Copy Constructor)");
        Array<int> original(3);
        original[0] = 1; original[1] = 2; original[2] = 3;
        
        Array<int> copy(original);
        std::cout << "Original before change: "; printArrayConst(original);
        std::cout << "Copy before change:     "; printArrayConst(copy);
        
        copy[0] = 999; // Modify copy
        std::cout << "Modified copy[0] to 999." << std::endl;
        
        std::cout << "Original after change:  "; printArrayConst(original);
        std::cout << "Copy after change:      "; printArrayConst(copy);
        
        if (original[0] != copy[0]) {
            std::cout << "SUCCESS: Deep copy confirmed." << std::endl;
        } else {
            std::cerr << "FAILURE: Shallow copy detected!" << std::endl;
        }

        printTitle("Test 5: Deep Copy (Assignment Operator)");
        Array<int> assigned;
        assigned = original; // Assignment
        std::cout << "Assigned before change: "; printArrayConst(assigned);
        
        assigned[1] = 888; // Modify assigned
        std::cout << "Modified assigned[1] to 888." << std::endl;
        
        std::cout << "Original after change:  "; printArrayConst(original);
        std::cout << "Assigned after change:  "; printArrayConst(assigned);

        if (original[1] != assigned[1]) {
            std::cout << "SUCCESS: Deep copy confirmed." << std::endl;
        } else {
            std::cerr << "FAILURE: Shallow copy detected!" << std::endl;
        }

        printTitle("Test 6: Out of Bounds Exception");
        try {
            std::cout << "Accessing index " << n << " (size is " << n << ")..." << std::endl;
            intArr[n] = 100;
            std::cerr << "FAILURE: Exception was NOT thrown!" << std::endl;
        } catch (const std::exception& e) {
            std::cout << "SUCCESS: Caught expected exception: " << e.what() << std::endl;
        }

        try {
            std::cout << "Accessing index -1..." << std::endl;
            intArr[-1] = 100; // -1 as unsigned int is huge
            std::cerr << "FAILURE: Exception was NOT thrown!" << std::endl;
        } catch (const std::exception& e) {
            std::cout << "SUCCESS: Caught expected exception: " << e.what() << std::endl;
        }

        printTitle("Test 7: Self-Assignment");
        Array<int> selfAssign(2);
        selfAssign[0] = 42;
        selfAssign = selfAssign;
        std::cout << "After self-assignment: " << selfAssign[0] << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Unhandled exception: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
