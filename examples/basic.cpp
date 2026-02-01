#include <@NAME@/@NAME@.h>
#include <iostream>

int main() {
    std::cout << @NAME@::greet("World") << "\n";
    std::cout << "2 + 3 = " << @NAME@::add(2, 3) << "\n";
    std::cout << "5 * 2 = " << @NAME@::multiply(5, 2) << "\n";
    std::cout << "Library Version: " << @NAME@::version() << "\n";
    std::cout << "Library Author: " << @NAME@::author() << "\n";
    std::cout << "Library Name: " << @NAME@::name() << "\n";
    return 0;
}
