#include<iostream>
#include<cstdlib>
#include<ranges>

class X : public std::ranges::view_interface<X> {
public:
	X(){
		value_x[0] = 1;
		value_x[1] = 2;
		value_x[2] = 3;
		value_x[3] = 4;
	}
	auto begin() {
		return value_x;
	}
	auto end() {
		return value_x + 4;
	}
	int value_x[4];
};

int main(void) {
	X x;
	for(const auto &i: x) {
		std::cout << i << '\n';
	}
	static_assert(std::ranges::view<X>);
	for(auto &i : std::ranges::ref_view(x) | std::views::reverse) {
		i = i*i;
		std::cout << i << '\n';
	}
	for(auto &i : x) {
		std::cout << i << '\n';
	}
	return EXIT_SUCCESS;
}

