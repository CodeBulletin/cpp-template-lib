#pragma once

#include <string>

namespace lib {

inline std::string greet(std::string_view name) {
    return "Hello, " + std::string{name};
}

inline int add(int a, int b) {
    return a + b;
}

}
