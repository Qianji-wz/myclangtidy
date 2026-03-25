// G.ENU.01-CPP:
// 优先使用枚举类而不是普通枚举。

// 反例：普通枚举
enum Color { RED = 1, GREEN = 2 };
enum Fruit { APPLE = 1, ORANGE = 2 };

// 正例：枚举类
enum class SafeColor { Red = 1, Green = 2 };
enum class SafeFruit { Apple = 1, Orange = 2 };

int main() {
  Color c = RED;
  Fruit f = APPLE;

  // 反例场景：不同普通枚举混用，容易发生隐式转换和误用。
  int mixed = c + f;
  bool cmp = (c == static_cast<Color>(f));

  SafeColor sc = SafeColor::Red;
  SafeFruit sf = SafeFruit::Apple;

  // 正例场景：枚举类需要显式转换，类型边界清晰。
  int safe_mix = static_cast<int>(sc) + static_cast<int>(sf);

  return mixed + static_cast<int>(cmp) + safe_mix;
}
