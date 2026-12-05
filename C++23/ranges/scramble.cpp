#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <random>
#include <ranges>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

std::random_device rd;
std::mt19937 gen(rd());

std::string shuffle_word(std::string_view value) {
    std::string text{value};
    if (text.length() >= 4) {
        auto m = std::ranges::subrange(text.begin() + 1, text.end() - 1);
        std::ranges::shuffle(m, gen);
    }
    return text;
}

void split_words(std::istream &in) {
    std::string word;
    char c;
    while (in.get(c)) {
        unsigned char ch = static_cast<unsigned char>(c);
        if (isalpha(ch) || isdigit(ch)) {
            word += ch;
        } else {
            if (word.length() > 0) {
                std::cout << shuffle_word(word) << " ";
                word.clear();
            }
        }
    }
    if (!word.empty()) {
        std::cout << shuffle_word(word) << std::endl;
    }
}

int main(int argc, char **argv) {
    split_words(std::cin);
    return EXIT_SUCCESS;
}
