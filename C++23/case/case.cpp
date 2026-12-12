#include<iostream>
#include<generator>
#include<cctype>
#include<cstdlib>

std::generator<char> encodeChar(std::istream &stream) {
	char c;
	bool sw = true;

	while(stream.get(c)) {
		unsigned char ch = static_cast<unsigned char>(c);
		c = sw ? std::toupper(ch) : std::tolower(ch);
		if(std::isalpha(ch)) sw = !sw;
		co_yield c;
	}
}

int main(void) {
	for(char c: encodeChar(std::cin)) 
		std::cout.put(c);
	return EXIT_SUCCESS;
}

