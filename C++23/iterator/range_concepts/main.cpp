#include <concepts>
#include <cstdlib>
#include <iostream>
#include <print>
#include <ranges>
#include <stdexcept>
#include <string_view>
#include <vector>

template <typename T>
concept IsSquareable = requires(T &t) { t = t * t; };

template <typename T>
concept IsComputable = requires(T &t, const T &s) {
    t = t + s;
    t = t * s;
    t = t / s;
    t = t - s;
};

template <typename T>
concept DivComparable = requires(T &t, const T &s) {
    t = t / s;
    { s == 0 } -> std::convertible_to<bool>;
};

template <typename T1, typename T2>
concept IsAddAssignable = requires(T1 &t, const T2 &s) { t += s; };

template <typename T, int SIZE> class Container : public std::ranges::view_interface<Container<T, SIZE>> {
  public:
    static_assert(SIZE > 0);
    Container() = default;
    auto begin() { return arr; }
    auto end() { return arr + SIZE; }
    auto begin() const { return arr; }
    auto end() const { return arr + SIZE; }

    // do stuff with arr
    void square()
        requires IsSquareable<T>
    {
        for (auto &i : arr) {
            i = i * i;
        }
    }
    void scale(const T t)
        requires IsComputable<T>
    {
        for (auto &i : arr) {
            i = i * t;
        }
    }
    template <typename T2>
    void add(const T2 t)
        requires IsAddAssignable<T, T2>
    {
        for (auto &i : arr) {
            i += t;
        }
    }
    void div(const T t)
        requires DivComparable<T>
    {
        if (t == 0)
            throw std::runtime_error("Division by zero");
        for (auto &i : arr) {
            i = i / t;
        }
    }

    T &operator[](std::size_t index) {
        if (index < SIZE)
            return arr[index];
        else
            throw std::runtime_error("out of bounds");
    }
    const T &operator[](std::size_t index) const {
        if (index < SIZE)
            return arr[index];
        else
            throw std::runtime_error("out of bounds");
    }

  private:
    T arr[SIZE]{};
};

int main(void) {
    Container<int, 10> values;
    values[0] = 1;
    values[1] = 2;
    values[2] = 3;
    values.square();
    values.div(4);
    std::println("{}", values);
    auto v = std::ranges::ref_view(values) | std::views::filter([](const auto &i) { return i > 0 && (i % 2 == 0); }) | std::ranges::to<std::vector>();

    for (auto &i : v) {
        i = i * 5;
    }
    for (const auto &i : v) {
        std::println("value: {}", i);
    }
    Container<std::string, 5> str_values;
    str_values[0] = "test ";
    str_values[1] = "two ";
    str_values.add("apples and bannas");
    str_values.add('!');
    std::println("{}", str_values);
    return EXIT_SUCCESS;
}
