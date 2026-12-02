#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

class Dim {
  public:
    Dim() = default;

    void push(const std::string &text) { strings.push_back(text); }
    char operator[](int x, int y) const { return strings.at(x).at(y); }

    char &operator[](int x, int y) { return strings.at(x).at(y); }

  private:
    std::vector<std::string> strings;
};

int main(void) {
    Dim dimension;
    dimension.push("Hello, World");
    dimension.push("C++23");
    std::cout << dimension[0, 1];
    dimension[0, 1] = 'E';
    std::cout << dimension[0, 1];
    std::cout << std::endl;
    return EXIT_SUCCESS;
}
