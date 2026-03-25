// G.CLS.05-CPP:
// 移动构造函数和移动赋值操作符应该同时声明。

class BadMoveCtorOnly {
public:
  BadMoveCtorOnly() = default;
  BadMoveCtorOnly(BadMoveCtorOnly &&) = default; // 反例：仅声明移动构造

  int value_{0};
};

class BadMoveAssignOnly {
public:
  BadMoveAssignOnly() = default;
  BadMoveAssignOnly &
  operator=(BadMoveAssignOnly &&) = default; // 反例：仅声明移动赋值

  int value_{0};
};

class GoodMoveCtorAndAssign {
public:
  GoodMoveCtorAndAssign() = default;
  ~GoodMoveCtorAndAssign() = default;
  GoodMoveCtorAndAssign(const GoodMoveCtorAndAssign &) = default;
  GoodMoveCtorAndAssign &operator=(const GoodMoveCtorAndAssign &) = default;
  GoodMoveCtorAndAssign(GoodMoveCtorAndAssign &&) = default;
  GoodMoveCtorAndAssign &operator=(GoodMoveCtorAndAssign &&) = default;

  int value_{0};
};

int main() {
  BadMoveCtorOnly bad1;
  BadMoveAssignOnly bad2;
  GoodMoveCtorAndAssign good;

  (void)bad1;
  (void)bad2;
  (void)good;
  return 0;
}
