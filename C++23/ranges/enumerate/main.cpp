#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <map>
#include <print>
#include <ranges>
#include <vector>

int main(void) {
    std::vector<int> v{10, 20, 30};
    auto r = v | std::views::enumerate | std::ranges::to<std::map>();
    std::println("{}", r);
    return EXIT_SUCCESS;
}
