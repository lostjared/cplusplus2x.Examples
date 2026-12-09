#include<iostream>
#include<string>
#include<generator>
#include<iterator>
#include<cstdlib>
#include<print>
#include<vector>

std::generator<std::string> line(std::istream &in) {
	std::string s;
	while(std::getline(in, s)) {
		co_yield s;
	}
}

int main(void) {
	auto g = line(std::cin);
	auto input = g | std::ranges::to<std::vector>();
	std::println("{}", input);
	return EXIT_SUCCESS;
}

