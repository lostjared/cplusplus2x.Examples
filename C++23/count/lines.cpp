#include <algorithm>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <generator>
#include <print>
#include <ranges>
#include <regex>
#include <string>
#include<functional>

std::generator<char> yield_lines(std::istream &in, bool duplicate) {
    char c = 0;
    char prev_c = 0;
    while (in.get(c)) {
        if (c == '\r')
            continue;
        if (c == '\n' && (duplicate || prev_c != '\n')) {
            co_yield c;
        }
        prev_c = c;
    }
}

std::pair<std::size_t, std::size_t> count_dir(std::string_view directory, std::string_view r, bool dup) {
    std::string pattern(r);
    std::regex ex(pattern);
    std::size_t c = 0, num = 0;
    try {
        auto val = std::filesystem::recursive_directory_iterator(directory) | std::views::filter([&](const auto &e) { return e.is_regular_file() && std::regex_search(e.path().filename().string(), ex); }) 
		| std::views::transform(&std::filesystem::directory_entry::path);

        std::ranges::for_each(val, [&](const auto &f) {
            std::ifstream file(f);
            if (file.is_open()) {
                std::size_t cx = std::ranges::distance(yield_lines(file, dup));
                std::println("{}: {}", f.string(), cx);
                c += cx;
                ++num;
            }
        });

    } catch (const std::exception &e) {
        std::println("{}", e.what());
    }
    return std::make_pair(num, c);
}

int main(int argc, char **argv) {
    if (argc == 3 || argc == 4) {
        bool d;
        if (argc == 4)
            d = std::string_view(argv[3]) == "true";
        else
            d = false;
        auto [num, c] = count_dir(argv[1], argv[2], d);
        std::println("{} files - {} lines", num, c);
    } else {
        std::println(stderr, "Error requires arguments:\n{} directory regex true/false", argv[0]);
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
