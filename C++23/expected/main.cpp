#include <cstdlib>
#include <expected>
#include <iostream>
#include <string>

void echo_value(std::expected<int, std::string> &e) {
    if (e)
        std::cout << *e << "\n";
    else
        std::cout << e.error() << "\n";
}

int main(void) {

    std::expected<int, std::string> e{};
    std::cout << "Enter 10: ";
    int value = 0;
    std::cin >> value;
    if (value != 10) {
        e = std::unexpected("not 10");
    } else {
        e = value;
    }
    echo_value(e);

    return EXIT_SUCCESS;
}
