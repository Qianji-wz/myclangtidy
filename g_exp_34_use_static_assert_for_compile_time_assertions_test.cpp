#include <cassert>

// G.EXP.34-CPP:
// 编译期可确定的断言检查使用 static_assert。

void bad_runtime_assert_for_compile_time_condition() {
  // 反例：条件是编译期常量，却使用了 assert。
  assert(sizeof(long) >= 4);
}

void good_static_assert_for_compile_time_condition() {
  // 正例：编译期条件使用 static_assert。
  static_assert(sizeof(long) >= 4, "long must be at least 32-bit");
}

int good_runtime_assert_for_runtime_condition(int v) {
  // 正例：运行期条件继续使用 assert。
  assert(v >= 0);
  return v;
}

int main() {
  bad_runtime_assert_for_compile_time_condition();
  good_static_assert_for_compile_time_condition();
  return good_runtime_assert_for_runtime_condition(1);
}
