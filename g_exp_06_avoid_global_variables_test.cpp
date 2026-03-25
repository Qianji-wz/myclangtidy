#include <string>

// G.EXP.06-CPP:
// 避免使用全局变量。

// 反例：具有静态存储期的全局对象。
std::string g_name = "global";

// 正例：使用局部自动变量。
int use_local_value() {
  std::string local = "ok";
  return static_cast<int>(local.size());
}

int main() { return static_cast<int>(g_name.size() + use_local_value()); }
