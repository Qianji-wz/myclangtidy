// G.EXP.03-CPP:
// 使用 using 定义类型别名。

// 反例：使用 typedef
typedef unsigned long LegacyId;
typedef int (*LegacyCallback)(int);

// 正例：使用 using
using ModernId = unsigned long;
using ModernCallback = int (*)(int);

int plus_one(int v) { return v + 1; }

int main() {
  LegacyId old_id = 1;
  ModernId new_id = 2;

  LegacyCallback old_cb = plus_one;
  ModernCallback new_cb = plus_one;

  return static_cast<int>(old_id + new_id + old_cb(1) + new_cb(1));
}
