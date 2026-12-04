// monadic
#include <cstdlib>
#include <expected>
#include <iostream>

std::expected<int, std::string> even(int x) {
    if (x % 2 == 0)
        return x;
    return std::unexpected(" Value is odd");
}

std::expected<int, std::string> f(int value) {
    std::cout << "value is: " << value << std::endl;

    return std::unexpected("");
}

int main(void) {
    auto ex = even(10);
    auto result = ex.and_then(f).transform([](int value) { return value * 4; });
    if (result)
        std::cout << "Transformed: " << *result << std::endl;
    return EXIT_SUCCESS;
}
