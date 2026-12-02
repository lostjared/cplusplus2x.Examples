#include <cstdint>
#include <cstdlib>
#include <print>
#include <ranges>
#include <string>

class Member {
  public:
    Member(int value) : value{value} {}
    void printString(this const Member &mem, const std::string &text) { std::println("{}:{}\n", text, mem.value); }

  private:
    int value = 0;
};

int main(void) {
    Member mem{255};
    mem.printString("Hello World");
    auto fib_recur = [](this auto self, std::uint64_t n) -> std::uint64_t {
        if (n <= 1)
            return n;
        return self(n - 1) + self(n - 2);
    };
    for (std::uint64_t index : std::views::iota(0, 10)) {
        std::println("fib(10) = {}", fib_recur(index));
    }
    return EXIT_SUCCESS;
}
