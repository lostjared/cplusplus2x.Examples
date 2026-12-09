#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <print>
#include <ranges>
#include <tuple>
#include <vector>

int main(void) {
    std::vector<int> v1{0, 4, 2, 6};
    std::vector<int> v2{9, 10, 15, 2};
    auto r1 = std::views::zip(v1, v2);
    auto r3 = std::views::zip_transform(std::plus{}, v1, v2);
    std::println("{}", r1);
    std::println("{}", r3);
    for (auto t : v1 | std::views::adjacent<2>) {
        const auto [cx1, cx2] = t;
        std::println("{}:{}", cx1, cx2);
    }
    return EXIT_SUCCESS;
}
