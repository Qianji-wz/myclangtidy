#include <cstdint>

// G.EXP.14-CPP:
// 使用由 C++ 提供的类型转换操作，避免 C 风格类型转换。

int bad_c_style_casts(double v, void *raw) {
  // 反例：C 风格转换。
  int a = (int)v;
  int *p = (int *)raw;
  std::uintptr_t addr = (std::uintptr_t)p;

  int deref = 0;
  if (p != nullptr) {
    deref = *p;
  }
  return a + deref + static_cast<int>(addr & 1U);
}

int good_cpp_style_casts(double v, void *raw, const int *src) {
  // 正例：使用 C++ 显式转换。
  int a = static_cast<int>(v);
  int *p = static_cast<int *>(raw);
  std::uintptr_t addr = reinterpret_cast<std::uintptr_t>(p);

  const int *cp = src;
  int *modifiable = const_cast<int *>(cp);

  int deref = 0;
  if (modifiable != nullptr) {
    deref = *modifiable;
  }
  return a + deref + static_cast<int>(addr & 1U);
}

int main() {
  int x = 7;
  return bad_c_style_casts(3.8, &x) + good_cpp_style_casts(2.4, &x, &x);
}
