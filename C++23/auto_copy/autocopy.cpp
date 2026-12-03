#include <cstdlib>
#include <iostream>
#include <string>

class Object {
  public:
    Object() { std::cout << "Constructor()\n"; }
    Object(const Object &o) { std::cout << "Copy Constructor()\n"; }
    void hello() { std::cout << "Object::hello\n"; }
};

int main(int argc, char **argv) {
    Object obj;
    auto c(obj);
    c.hello();
    return EXIT_SUCCESS;
}
