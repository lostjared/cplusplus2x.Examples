#include <algorithm>
#include <cstdlib>
#include <generator>
#include <iostream>
#include <iterator>
#include <random>
#include <ranges>
#include <vector>

template <typename S, typename T>
concept can_stream = requires(S &s, T &t) { static_cast<bool>(s >> t); };

template <typename S, typename T>
std::generator<T> tokenize(S &in)
    requires can_stream<S, T>
{
    T token;
    while (in >> token) {
        co_yield token;
    }
}

int main(void) {
    std::mt19937 rng(std::random_device{}());
    auto value = tokenize<std::istream, std::string>(std::cin) | std::ranges::to<std::vector>();
    std::ranges::shuffle(value, rng);
    std::ranges::copy(value | std::views::join_with(' '), std::ostreambuf_iterator<char>(std::cout));
    return EXIT_SUCCESS;
}
