#include<iostream>
#include<cstdlib>

class X {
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
	return EXIT_SUCCESS;
}

