// G.EXP.06-CPP:
// 避免使用全局变量（当前 clang-tidy 检查项对非 const 全局变量告警）。

// 反例：非 const 全局变量
int g_bad_counter = 0;
static double g_bad_ratio = 1.0;

// 正例：const/constexpr 全局常量
const int k_good_port = 8080;
constexpr int k_good_limit = 64;

int bump_bad_counter() {
  ++g_bad_counter;
  g_bad_ratio += 0.5;
  return g_bad_counter + static_cast<int>(g_bad_ratio);
}

int use_good_constants() { return k_good_port + k_good_limit; }

int use_local_static() {
  // 局部静态变量不是全局变量，用于对比场景。
  static int local_cache = 0;
  ++local_cache;
  return local_cache;
}

int main() {
  return bump_bad_counter() + use_good_constants() + use_local_static();
}
