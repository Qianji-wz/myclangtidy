// G.ERR.07-CPP:
// 在构造函数的函数级 try-catch 的 catch 块内，不能使用基类以及成员变量。

struct Base {
  explicit Base(int value) : value_(value) {}
  int value_;
};

// 反例：在构造函数 function-try-block 的 catch 中访问成员与基类。
struct BadCtorTry : Base {
  BadCtorTry() try : Base(1), member_(2) {
  } catch (...) {
    member_ = 0; // 违规：访问成员变量
    value_ = 0;  // 违规：访问基类成员
  }

  int member_;
};

// 正例：catch 中不访问成员/基类，只做日志或直接重新抛出。
struct GoodCtorTry : Base {
  GoodCtorTry() try : Base(1), member_(2) {
  } catch (...) {
    throw;
  }

  int member_;
};

int main() {
  try {
    GoodCtorTry good;
    (void)good;
  } catch (...) {
  }

  return 0;
}
