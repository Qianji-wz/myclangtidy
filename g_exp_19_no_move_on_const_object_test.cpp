#include <string>
#include <utility>

// G.EXP.19-CPP:
// 禁止使用 std::move 操作 const 对象。

std::string bad_move_const_object() {
  const std::string src = "const-data";

  // 反例：对 const 对象使用 std::move，实际仍会走拷贝语义。
  std::string dst = std::move(src);
  return dst;
}

std::string good_move_non_const_object() {
  std::string src = "mutable-data";

  // 正例：对非常量对象使用 std::move。
  std::string dst = std::move(src);
  return dst;
}

std::string good_copy_const_object() {
  const std::string src = "copy-data";

  // 正例：const 对象按拷贝语义显式复制。
  std::string dst = src;
  return dst;
}

int main() {
  return static_cast<int>(bad_move_const_object().size() +
                          good_move_non_const_object().size() +
                          good_copy_const_object().size());
}
