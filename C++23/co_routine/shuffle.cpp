#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
#include <ranges>
#include <sstream>
#include <string>
#include <vector>
#include <generator>
#include <iterator>

std::generator<std::string> split_words(std::istream &in) {
    std::string word;
    std::vector<std::string> v;
    char c;
    while (in.get(c)) {
        unsigned char ch = static_cast<unsigned char>(c);
        if (isalpha(ch) || isdigit(ch)) {
            word += ch;
        } else {
            if (word.length() > 0) {
                co_yield word;
                word.clear();
            }
        }
    }
    if (!word.empty()) {
        co_yield word;
    }
}

int main(void) {
    auto words = split_words(std::cin) | std::ranges::to<std::vector<std::string>>();
    std::random_device rd;
    std::mt19937 rng(rd());
    std::ranges::shuffle(words, rng);
    std::ranges::copy(words | std::views::join_with(' '), std::ostreambuf_iterator<char>(std::cout));
    std::cout.put('\n');
    return EXIT_SUCCESS;
}
