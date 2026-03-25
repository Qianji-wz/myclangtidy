// G.ENU.02-CPP:
// 避免定义未命名的枚举。

// 反例：未命名枚举
enum { BAD_RED = 1, BAD_GREEN = 2 };

// 正例：命名枚举
enum NamedColor { GOOD_RED = 1, GOOD_GREEN = 2 };

// 正例：命名枚举类
enum class SafeColor { Red = 1, Green = 2 };

int main() {
  int a = BAD_RED + BAD_GREEN;
  NamedColor c = GOOD_RED;
  SafeColor sc = SafeColor::Red;
  return a + static_cast<int>(c) + static_cast<int>(sc);
}
