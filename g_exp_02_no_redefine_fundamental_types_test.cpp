#include <cstdint>

// G.EXP.02-CPP:
// 不要重复定义基本类型。
// 说明：clang-tidy 21.1.8 暂无直接内建检查项，当前用例用于规范示例与人工审查。

// 反例：对基本类型再次定义别名，容易造成语义混乱。
using BadInt = int;
using BadByte = unsigned char;

BadInt bad_add(BadInt a, BadInt b) {
    BadByte carry = 0U;
    return a + b + static_cast<BadInt>(carry);
}

// 正例：直接使用标准类型，不重复定义基本类型。
std::int32_t good_add(std::int32_t a, std::int32_t b) {
    std::uint8_t carry = 0U;
    return a + b + static_cast<std::int32_t>(carry);
}

int main() { return static_cast<int>(bad_add(1, 2) + good_add(3, 4)); }
