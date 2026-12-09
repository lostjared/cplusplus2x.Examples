#include <cstdlib>
#include <iostream>
#include <print>
#include <ranges>
#include <set>
#include <vector>

int main(void) {

    std::vector<int> v1{5, 10, 3, 15, 20, 20};
    auto even = [](auto i) { return i % 2 == 0; };
    auto square = [](auto i) { return i * i; };
    auto value = v1 | std::views::filter(even) | std::views::transform(square);
    auto ev = std::ranges::to<std::set>(value);
    std::println("value: {}", value);
    std::println("set: {}", ev);
    return EXIT_SUCCESS;
}
