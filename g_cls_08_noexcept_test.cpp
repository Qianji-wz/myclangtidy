#include <cstddef>
#include <utility>
// G.CLS.08-CPP:
// delete 操作符、移动构造函数、移动赋值操作符、swap 函数应该有 noexcept 声明。

class BadNoexceptOps {
public:
  BadNoexceptOps() = default;
  BadNoexceptOps(const BadNoexceptOps &) = default;
  BadNoexceptOps &operator=(const BadNoexceptOps &) = default;
  // 反例：移动操作未声明 noexcept
  BadNoexceptOps(BadNoexceptOps &&) {}
  BadNoexceptOps &operator=(BadNoexceptOps &&) { return *this; }
  ~BadNoexceptOps() = default;
  int size() const { return 10; }

private:
  int value_{0};
};

class GoodNoexceptOps {
public:
  GoodNoexceptOps() = default;
  GoodNoexceptOps(const GoodNoexceptOps &) = default;
  GoodNoexceptOps &operator=(const GoodNoexceptOps &) = default;
  GoodNoexceptOps(GoodNoexceptOps &&) noexcept = default;
  GoodNoexceptOps &operator=(GoodNoexceptOps &&) noexcept = default;
  ~GoodNoexceptOps() = default;
  int size() const noexcept { return 10; }

private:
  int value_{0};
};

int main() {
  BadNoexceptOps bad1;
  GoodNoexceptOps good1;
  return 0;
}
