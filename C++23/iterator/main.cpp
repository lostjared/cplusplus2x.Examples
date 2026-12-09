#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
#include <ranges>
#include <vector>

class X : public std::ranges::view_interface<X> {
  public:
    X() {
        value_x[0] = 1;
        value_x[1] = 2;
        value_x[2] = 3;
        value_x[3] = 4;
    }
    auto begin() { return value_x; }
    auto end() { return value_x + 4; }
    int value_x[4];
};

int main(void) {
    X x;
    for (const auto &i : x) {
        std::cout << i << '\n';
    }
    static_assert(std::ranges::view<X>);
    std::mt19937 rng(std::random_device{}());
    std::ranges::shuffle(x, rng);
    for (auto &i : std::ranges::ref_view(x) | std::views::reverse) {
        i = i * i;
        std::cout << i << '\n';
    }
    std::ranges::sort(x);
    auto values = std::ranges::ref_view(x) | std::views::filter([](const auto &s) { return s % 2 == 0; }) | std::ranges::to<std::vector>();

    for (auto &i : values) {
        std::cout << "v: " << i << '\n';
    }
    return EXIT_SUCCESS;
}
