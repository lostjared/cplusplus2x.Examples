#include <cstdlib>
#include <generator>
#include <iostream>
#include <print>
#include <ranges>
#include <span>
#include <spanstream>
#include <string>
#include <vector>

std::generator<int> proc_integer(std::ispanstream &input) {
    int value = 0;
    while (input >> value) {
        co_yield value;
    }
}

int main(void) {
    char buffer[1024]{};
    std::span<char, 1024> buf(buffer);
    std::ospanstream sbuf(buf);
    sbuf << "Hello World";
    auto v = std::views::transform(buf, [](const auto &i) { return tolower(static_cast<unsigned char>(i)); });
    std::println("{}", buffer);
    std::println("{}", v);
    char input_ch[1024] = {"1 2 3 4"};
    std::span<char, 1024> input_buffer(input_ch);
    std::ispanstream input_stream(input_buffer);
    auto val = proc_integer(input_stream) | std::ranges::to<std::vector>();
    std::println("{}", val);
    for (auto [i, z] : val | std::views::reverse | std::views::enumerate) {
        std::println("reverse: index[{}]: {}", i, z);
    }
    return EXIT_SUCCESS;
}
