#include<iostream>
#include<ranges>
#include<algorithm>
#include<generator>
#include<iterator>
#include<cstdlib>
#include<vector>
#include<random>

std::generator<std::string> tokenize(std::istream &in) {
	std::string token;
	while(in >> token) {
		co_yield token;
		token.clear();
	}
}

int main(void) {
	std::mt19937 rng(std::random_device{}());
	auto value = tokenize(std::cin) 
		| std::ranges::to<std::vector>();
	std::ranges::shuffle(value, rng);
	std::ranges::copy(value 
			| std::views::join_with(' '), 
			std::ostreambuf_iterator<char>(std::cout));
	return EXIT_SUCCESS;
}

