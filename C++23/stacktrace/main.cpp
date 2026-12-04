#include <cstdlib>
#include <iostream>
#include <print>
#include <stacktrace>
#include <string>

void test2() { throw std::runtime_error("Test 2"); }

void test1() {
    std::cout << "function test1\n";
    test2();
}

int main(void) {
    try {
        test1();
    } catch (std::runtime_error &e) {
        std::println(stderr, "{}", e.what());
        auto trace = std::stacktrace::current();
        std::println("{}", trace);
    }
    return EXIT_SUCCESS;
}
