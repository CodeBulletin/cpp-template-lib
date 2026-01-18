#include <lib/lib.h>
#include <iostream>

int main() {
    std::cout << lib::greet("World") << "\n";
    std::cout << "2 + 3 = " << lib::add(2, 3) << "\n";
}
