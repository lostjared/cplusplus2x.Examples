#include <cstdlib>
#include <iostream>
#include <print>
#include <utility>
#include <vector>

template <typename T, typename C> void fill(T &type, C &&value) { type.push_back(std::forward<C>(value)); }

struct Rectangle {
    int x1, x2;
    int y1, y2;
};

template <typename T, typename R> void fill_rect(T &type, R &&value) { type.push_back(std::forward_like<R>(value.x1 + value.x2 + value.y1 + value.y2)); }

int main(void) {

    std::vector<int> v{0, 1, 2, 3, 4};
    int x = 50;
    fill(v, 55);
    fill(v, x);
    fill(v, std::move(x));

    std::println("{}", v);

    Rectangle r{0, 1, 0, 1};
    fill_rect(v, Rectangle{});
    fill_rect(v, r);
    fill_rect(v, std::move(r));

    std::println("{}", v);

    return EXIT_SUCCESS;
}
