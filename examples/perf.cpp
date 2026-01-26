#include <@NAME@/@NAME@.h>
#include <chrono>
#include <iostream>

int main() {
    constexpr int N = 1'000'000;
    int result = 0;

    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 0; i < N; ++i)
        result = @NAME@::add(result, i);
    auto end = std::chrono::high_resolution_clock::now();

    std::cout << "Result: " << result << "\n";
    std::cout << "Elapsed (ns): "
              << std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count()
              << "\n";
}
