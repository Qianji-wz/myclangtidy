#include <cstddef>

// G.EXP.35-CPP:
// 使用 nullptr 作为空指针常量。

int deref_or_zero(const int *p) {
  if (p == nullptr) {
    return 0;
  }
  return *p;
}

int bad_use_zero_or_null() {
  int *p1 = 0;    // 反例：使用 0 作为空指针常量。
  int *p2 = NULL; // 反例：使用 NULL 作为空指针常量。

  return deref_or_zero(p1) + deref_or_zero(p2);
}

int good_use_nullptr() {
  int *p = nullptr; // 正例：统一使用 nullptr。
  return deref_or_zero(p);
}

int main() { return bad_use_zero_or_null() + good_use_nullptr(); }
