#include <cstdlib>
#include <iostream>
#include <print>
#include <ranges>
#include <vector>

int main(void) {

    auto r = std::views::iota(1, 100) | std::ranges::to<std::vector>();
    std::println("{}", r);
    std::println("{}", std::views::iota(1, 4));
    return EXIT_SUCCESS;
}
