#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <print>
#include <regex>
#include <string>

std::size_t count_lines(std::istream &in, bool duplicate) {
    std::size_t count_l = 0;
    char ch;
    bool d = false;
    while (in.get(ch)) {
        if (ch == '\r')
            continue;
        if (duplicate) {
            if (ch == '\n')
                ++count_l;
        } else {
            if (ch == '\n') {
                if (d == false) {
                    ++count_l;
                    d = true;
                }
            } else {
                d = false;
            }
        }
    }
    return count_l;
}

std::pair<std::size_t, std::size_t> count_dir(std::string_view directory, std::string_view r, bool dup) {
    std::string pattern(r);
    std::regex ex(pattern);
    std::size_t c = 0, num = 0;
    for (const auto &e : std::filesystem::recursive_directory_iterator(directory)) {
        if (e.is_regular_file() && std::regex_search(e.path().filename().string(), ex)) {
            std::string fname = e.path().string();
            std::ifstream file(fname);
            if (file.is_open()) {
                std::size_t cx = count_lines(file, dup);
                std::println("{} = {}", fname, cx);
                c += cx;
                ++num;
            }
        }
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
