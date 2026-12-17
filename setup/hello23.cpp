// g++ 14 / C++23 の動作確認
//   cmake -B build && cmake --build build && ./build/setup/hello23
#include <charconv>
#include <expected>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

static_assert(__GNUC__ == 14, "g++ 14 でビルドしてください");

// 成功なら int、失敗ならエラーメッセージを返す
std::expected<int, std::string> parse_int(std::string_view s) {
    int value{};
    const char* end = s.data() + s.size();
    auto [ptr, ec] = std::from_chars(s.data(), end, value);
    if (ec != std::errc{} || ptr != end) {
        return std::unexpected("整数ではありません: " + std::string(s));
    }
    return value;
}

int main() {
    std::println("compiler: g++ {}.{}.{}, __cplusplus = {}",
                 __GNUC__, __GNUC_MINOR__, __GNUC_PATCHLEVEL__, __cplusplus);

    // std::expected
    for (std::string_view s : {"42", "4x2"}) {
        if (auto r = parse_int(s)) {
            std::println("expected: {} -> {}", s, *r);
        } else {
            std::println("expected: {} -> エラー（{}）", s, r.error());
        }
    }

    // std::ranges（enumerate と ranges::to は C++23）
    auto squares = std::views::iota(1, 11)
                 | std::views::filter([](int n) { return n % 2 == 0; })
                 | std::views::transform([](int n) { return n * n; })
                 | std::ranges::to<std::vector>();
    for (auto [i, v] : squares | std::views::enumerate) {
        std::println("ranges: squares[{}] = {}", i, v);
    }
}
