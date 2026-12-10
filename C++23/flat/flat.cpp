#include <cstdlib>
#include <flat_map>
#include <flat_set>
#include <print>
#include <ranges>

constexpr const char *getvalue() {
    if consteval {
        return "compile time";
    } else {
        return "runtime";
    }
    std::unreachable();
}

int main(void) {

    std::flat_set<int> v{0, 1, 2, 3};
    auto rv = std::views::transform(v, [](auto i) { return i * i; });
    std::println("{}", rv);
    std::flat_map<std::string, std::string> m{{"test", "one"}, {"temp", "two"}};
    std::println("{}", m);
    std::println("{}", getvalue());
    static constexpr const char *c = getvalue();
    std::println("{}", c);
    m[c] = "test 1 2 3";
    for (const auto &i : m) {
        std::println("value is: {} : {}", i.first, i.second);
    }
    return EXIT_SUCCESS;
}
