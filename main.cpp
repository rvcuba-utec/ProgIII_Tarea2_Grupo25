#include <concepts>
#include <iostream>
#include <iterator>
#include <vector>
#include <stdexcept>
#include <functional>
#include "test.cpp"

namespace core_numeric {
template <typename T>
concept Addable = requires(T a, T b) {
    {a + b} -> std::same_as<T>;
};

template<typename C>
concept Iterable = requires(C c) {
    std::begin(c); std::end(c);
};

template <typename T>
concept Divisible = requires(T a, std::size_t n) {
    {a / n} -> std::same_as<T>;
};

template <typename T>
concept Comparable = requires(T a, T b) {
    {a < b} -> std::convertible_to<bool>;
    {a > b} -> std::convertible_to<bool>;
} && (std::is_arithmetic_v<T> || requires {T(0.0);});

template<Iterable C>
std::size_t count_elements(const C& container) {
    std::size_t n = 0;
    for ([[maybe_unused]] const auto& _ : container) ++n;
    return n;
}

template<Iterable C>
requires Addable<typename C::value_type>
auto sum(const C& container) {
    using T = typename C::value_type;
    T result{};
    for (const auto& val : container) result = result + val;
    return result;
}

template <Iterable C>
requires Addable<typename C::value_type> && Divisible<typename C::value_type>
auto mean(const C& container) {
    using T = typename C::value_type;
    std::size_t n = count_elements(container);
    if (n == 0) throw std::invalid_argument("Vacio");
    auto s = sum(container);
    if constexpr (std::is_integral_v<T>) {
        return s / static_cast<T>(n);
    } else {
        return s / static_cast<double>(n);
    }
}

template<Iterable C>
requires Addable<typename C::value_type>
auto variance(const C& container) {
    using T = typename C::value_type;
    std::size_t n = count_elements(container);
    if (n == 0) throw std::invalid_argument("Vacio");
    T m = mean(container);
    T var_sum{};
    for (const auto& val : container) {
        var_sum = var_sum + (val - m) * (val - m);
    }
    return var_sum / n;
}

template<Iterable C>
requires Comparable<typename C::value_type>
auto max(const C& container) {
    using T = typename C::value_type;
    auto it = std::begin(container);
    if (it == std::end(container)) throw std::invalid_argument("Vacio");
    T max_val = *it;
    for (++it; it != std::end(container); ++it) {
        if (*it > max_val) max_val = *it;
    }
    return max_val;
}

template<Iterable C, typename Func>
auto transform_reduce(const C& container, Func func) {
    using T = typename C::value_type;
    using Ret = std::invoke_result_t<Func, T>;
    static_assert(Addable<Ret>, "Debe ser tipo Addable");
    Ret result{};
    for (const auto& val : container) result = result + func(val);
    return result;
}

template<typename T, typename... Args>
concept AllNumeric = (std::is_arithmetic_v<T> && ... && std::is_arithmetic_v<Args>);

template<typename T, typename... Args>
requires AllNumeric<T, Args...> && Addable<T>
T sum_variadic(T first, Args... args) {
    return (first + ... + args);
}

template<typename T, typename... Args>
requires AllNumeric<T, Args...> && Divisible<T>
T mean_variadic(T first, Args... args) {
    constexpr std::size_t N = 1 + sizeof...(args);
    return (first + ... + args) / N;
}

template<typename T, typename... Args>
requires AllNumeric<T, Args...> && Divisible<T>
T variance_variadic(T first, Args... args) {
    constexpr std::size_t N = 1 + sizeof...(args);
    T m = mean_variadic(first, args...);
    T var_sum{};
    auto add_sq = [&](T v) { var_sum = var_sum + (v - m) * (v - m); };
    (add_sq(first), (add_sq(args), ...));
    return var_sum / N;
}

template<typename T, typename... Args>
requires AllNumeric<T, Args...> && Comparable<T>
T max_variadic(T first, Args... args) {
    T max_val = first;
    auto update = [&](T v) { if (v > max_val) max_val = v; };
    (update(first), (update(args), ...));
    return max_val;
}
}

int main() {
    std::vector<int> v_int{1, 2, 3, 4};
    std::cout << core_numeric::sum(v_int) << "\n";
    std::vector<double> v_double{1.5, 2.5, 3.0};
    std::cout << core_numeric::sum(v_double) << "\n";
    std::vector<core_numeric::Coordenadas> v_coord{{1.0, 2.0}, {3.0, 4.0}};
    std::cout << core_numeric::sum(v_coord) << "\n";

    std::cout << core_numeric::mean(v_double) << "\n";
    std::vector<double> v_double2{1.0, 2.0, 4.0};
    std::cout << core_numeric::mean(v_double2) << "\n";

    std::vector<double> v_var{1.0, 2.0, 3.0, 4.0, 5.0};
    std::cout << core_numeric::variance(v_var) << "\n";

    std::vector<double> v_max{1.0, 2.7, 0.3};
    std::cout << core_numeric::max(v_max) << "\n";
    std::vector<core_numeric::Coordenadas> v_cmax{{1,1}, {3,4}, {0.5,0.5}};
    std::cout << core_numeric::max(v_cmax) << "\n";

    std::vector<double> v_tr{1.0, 2.0, 3.0};
    auto r1 = core_numeric::transform_reduce(v_tr, [](double x){ return x * x; });
    std::cout << r1 << "\n";

    std::cout << core_numeric::sum_variadic(1, 2, 3, 4) << "\n";
    std::cout << core_numeric::mean_variadic(0.1, 2, 3, 4) << "\n";
    std::cout << core_numeric::variance_variadic(1.0, 2.0, 3.0, 4.0) << "\n";
    std::cout << core_numeric::max_variadic(1, 2.7, 3, 4) << "\n";

    return 0;
}
