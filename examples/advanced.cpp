#include <@NAME@/@NAME@.h>
#include <vector>
#include <numeric>
#include <iostream>

int main() {
    std::vector<int> nums{1, 2, 3, 4, 5};

    int sum = std::accumulate(nums.begin(), nums.end(), 0, @NAME@::add);
    std::cout << "Sum = " << sum << "\n";
}
