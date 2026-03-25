// G.CLS.04-CPP:
// 拷贝构造函数和拷贝赋值操作符应该同时声明。

class BadCopyCtorOnly {
public:
  BadCopyCtorOnly() = default;
  BadCopyCtorOnly(const BadCopyCtorOnly &) = default; // 反例：仅声明拷贝构造

  int value_{0};
};

class BadCopyAssignOnly {
public:
  BadCopyAssignOnly() = default;
  BadCopyAssignOnly &
  operator=(const BadCopyAssignOnly &) = default; // 反例：仅声明拷贝赋值

  int value_{0};
};

class GoodCopyCtorAndAssign {
public:
  GoodCopyCtorAndAssign() = default;
  ~GoodCopyCtorAndAssign() = default;
  GoodCopyCtorAndAssign(const GoodCopyCtorAndAssign &) = default;
  GoodCopyCtorAndAssign &operator=(const GoodCopyCtorAndAssign &) = default;
  GoodCopyCtorAndAssign(GoodCopyCtorAndAssign &&) = default;
  GoodCopyCtorAndAssign &operator=(GoodCopyCtorAndAssign &&) = default;

  int value_{0};
};

int main() {
  BadCopyCtorOnly bad1;
  BadCopyAssignOnly bad2;
  GoodCopyCtorAndAssign good;

  (void)bad1;
  (void)bad2;
  (void)good;
  return 0;
}
