#include <cstdint>

// G.EXP.27-CPP:
// 使用恰当的基本类型作为操作符的操作数。
// 这里用乘法示例：若目标是 64 位结果，应在操作数侧先提升到 64 位。

std::int64_t bad_mul_with_narrow_operands(std::int32_t lhs, std::int32_t rhs) {
  // 反例：在 32 位上先做乘法，再隐式扩宽到 64 位，可能已发生溢出。
  return lhs * rhs;
}

std::int64_t good_mul_with_wide_operand(std::int32_t lhs, std::int32_t rhs) {
  // 正例：先把一个操作数提升到 64 位，再执行乘法。
  return static_cast<std::int64_t>(lhs) * rhs;
}

std::int64_t good_mul_with_wide_operands(std::int32_t lhs, std::int32_t rhs) {
  return static_cast<std::int64_t>(lhs) * static_cast<std::int64_t>(rhs);
}

int main() {
  std::int32_t a = 50000;
  std::int32_t b = 50000;

  return static_cast<int>(bad_mul_with_narrow_operands(a, b) +
                          good_mul_with_wide_operand(a, b) +
                          good_mul_with_wide_operands(a, b));
}
