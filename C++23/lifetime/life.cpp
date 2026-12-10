#include <cstdlib>
#include <iostream>
#include <print>

struct Values {
    int x = 0, y = 0, z = 0;
};

int main(void) {

    char buffer[sizeof(Values)];
    auto v = std::start_lifetime_as<Values>(buffer);
    v->x = 10;
    v->y = 20;
    v->z = 30;
    for (auto &c : buffer) {
        std::print("0x{:02X} ", c);
    }
    std::println("");

    return EXIT_SUCCESS;
}
