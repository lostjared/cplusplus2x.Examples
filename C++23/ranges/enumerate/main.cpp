#include<iostream>
#include<cstdlib>
#include<ranges>
#include<algorithm>
#include<map>
#include<vector>
#include<print>

int main(void) {
	std::vector<int>  v{10, 20, 30};
	auto r = v | std::views::enumerate | std::ranges::to<std::map>();
	std::println("{}", r);
	return EXIT_SUCCESS;
}

