#include <cstring>
#include <string>

// G.EXP.12-CPP:
// 禁止对 non-trivially-copyable 对象做逐位操作（memcpy/memset 等）。

struct NonTrivialRecord {
  std::string name;
  int id;
};

struct TrivialRecord {
  int id;
  double score;
};

int bad_bitwise_on_non_trivial() {
  NonTrivialRecord dst{"A", 1};
  NonTrivialRecord src{"B", 2};

  // 反例：对非 trivially copyable 类型做逐位拷贝/填充。
  std::memcpy(&dst, &src, sizeof(NonTrivialRecord));
  std::memset(&dst, 0, sizeof(NonTrivialRecord));

  return dst.id;
}

int good_ops_for_trivial() {
  TrivialRecord v{42, 9.5};

  // 正例：trivially copyable 类型允许逐位填充。
  std::memset(&v, 0, sizeof(TrivialRecord));

  TrivialRecord src{7, 8.5};
  std::memcpy(&v, &src, sizeof(TrivialRecord));
  return v.id;
}

int good_non_trivial_copy() {
  NonTrivialRecord dst{"X", 10};
  NonTrivialRecord src{"Y", 20};

  // 正例：非 trivially copyable 类型使用赋值语义。
  dst = src;
  return dst.id;
}

int main() {
  return bad_bitwise_on_non_trivial() + good_ops_for_trivial() +
         good_non_trivial_copy();
}
