#include "argx.hpp"
#include <iostream>
#include <print>
#include <string>

int main(int argc, char **argv) {
    arg::Argz<std::string> parser(argc, argv);
    parser.addFlag('c', "c input")
	    .addFlagValue('i', "input")
	    .addFlagValue('o', "output")
	    .addFlagValue(256, "input", "input value")
	    .addFlagValue(257, "output", "output value");
    arg::Argument<std::string> a;
    while (parser >> a) {
        switch (parser.flag) {
        case 'c':
            std::println("C  input.");
            break;
        case 'i':
        case 256:
            std::println("i input: {}", a.arg_value);
            break;
        case 'o':
        case 257:
            std::println("o output: {}", a.arg_value);
            break;
        }
    }
    return 0;
}
