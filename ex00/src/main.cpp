#include <iostream>
#include <string>
#include "whatever.hpp"

int main( void ) {
    {
        std::cout << "--- Subject Example (int) ---" << std::endl;
        int a = 2;
        int b = 3;
        ::swap( a, b );
        std::cout << "a = " << a << ", b = " << b << std::endl;
        std::cout << "min( a, b ) = " << ::min( a, b ) << std::endl;
        std::cout << "max( a, b ) = " << ::max( a, b ) << std::endl;
    }
    
    {
        std::cout << "\n--- Subject Example (string) ---" << std::endl;
        std::string c = "chaine1";
        std::string d = "chaine2";
        ::swap(c, d);
        std::cout << "c = " << c << ", d = " << d << std::endl;
        std::cout << "min( c, d ) = " << ::min( c, d ) << std::endl;
        std::cout << "max( c, d ) = " << ::max( c, d ) << std::endl;
    }

    {
        std::cout << "\n--- Additional Test (Equality) ---" << std::endl;
        int x = 42;
        int y = 42;
        // We expect the address of the returned reference to be &y
        const int& min_res = ::min(x, y);
        const int& max_res = ::max(x, y);

        std::cout << "x address: " << &x << ", y address: " << &y << std::endl;
        std::cout << "min(x, y) address: " << &min_res << " (Expected: " << &y << ")" << std::endl;
        std::cout << "max(x, y) address: " << &max_res << " (Expected: " << &y << ")" << std::endl;
        
        if (&min_res == &y && &max_res == &y)
            std::cout << "OK: Returned second argument on equality." << std::endl;
        else
            std::cout << "FAIL: Did not return second argument." << std::endl;
    }

    return 0;
}
