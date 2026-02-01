#ifndef @NAME@_H
#define @NAME@_H
#include <string>
#include <@NAME@/version.h>

namespace @NAME@ {
    inline std::string greet(std::string_view name) {
        return "Hello, " + std::string{name};
    }

    inline int add(int a, int b) {
        return a + b;
    }

    inline std::string version() {
        return PROJECT_VERSION;
    }

    inline std::string author() {
        return PROJECT_AUTHOR;
    }

    inline std::string name() {
        return PROJECT_NAME;
    }

    int multiply(int a, int b);
}

#endif // @NAME@_H
