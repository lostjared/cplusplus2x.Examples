#include <cstdlib>
#include <generator>
#include <iostream>
#include <iterator>
#include <print>
#include <string>
#include <vector>

std::generator<std::string> line(std::istream &in) {
    std::string s;
    while (std::getline(in, s)) {
        co_yield s;
    }
}

int main(void) {
    auto g = line(std::cin);
    auto input = g | std::ranges::to<std::vector>();
    std::println("{}", input);
    return EXIT_SUCCESS;
}
