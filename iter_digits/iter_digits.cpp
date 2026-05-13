#include <cstdint>
#include <cstdio>
#include <climits>

inline constexpr uint32_t POW10[10] = {
    1u, 10u, 100u, 1000u, 10000u, 100000u,
    1000000u, 10000000u, 100000000u, 1000000000u
};

[[nodiscard]] inline int digit_count(uint32_t n) noexcept {
    if (n < 10u)          return 1;
    if (n < 100u)         return 2;
    if (n < 1000u)        return 3;
    if (n < 10000u)       return 4;
    if (n < 100000u)      return 5;
    if (n < 1000000u)     return 6;
    if (n < 10000000u)    return 7;
    if (n < 100000000u)   return 8;
    if (n < 1000000000u)  return 9;
    return 10;
}

template <typename F>
inline void iter_digits(int n, F&& fn) noexcept {
    uint32_t u;
    if (n >= 0) {
        u = static_cast<uint32_t>(n);
    } else {
        u = static_cast<uint32_t>(-(n + 1)) + 1u;
    }

    if (u == 0u) { fn(0); return; }

    const int d   = digit_count(u);
    uint32_t  div = POW10[d - 1];

    do {
        fn(static_cast<int>(u / div));
        u   %= div;
        div /= 10u;
    } while (div > 0u);
}

int main() {
    auto print = [](int d) { std::printf("%d ", d); };

    struct Case { int val; const char* label; };
    Case cases[] = {
        {  1234567,  "正数   " },
        { -9870,     "负数   " },
        {  0,        "零     " },
        {  1,        "单位数 " },
        {  INT_MAX,  "INT_MAX" },
        {  INT_MIN,  "INT_MIN" },
    };

    for (auto& c : cases) {
        std::printf("%s (n=%-12d) → ", c.label, c.val);
        iter_digits(c.val, print);
        std::printf("\n");
    }
}