#include<iostream>
#include<ranges>
#include<algorithm>
#include<generator>
#include<iterator>
#include<cstdlib>
#include<vector>
#include<random>

template<typename T>
concept can_clear = requires(T t) {
	t.clear();
};	

template<typename T>
std::generator<T> tokenize(std::istream &in) requires can_clear<T> {
	T token;
	while(in >> token) {
		co_yield token;
		token.clear();
	}
}

int main(void) {
	std::mt19937 rng(std::random_device{}());
	auto value = tokenize<std::string>(std::cin) 
		| std::ranges::to<std::vector>();
	std::ranges::shuffle(value, rng);
	std::ranges::copy(value 
			| std::views::join_with(' '), 
			std::ostreambuf_iterator<char>(std::cout));
	return EXIT_SUCCESS;
}

