#include <stdexcept>

// G.ERR.02-CPP:
// 抛异常时应抛对象本身，而不是指向对象的指针。

struct MyException : std::runtime_error {
  MyException() : std::runtime_error("err") {}
};

void bad_throw_ptr(bool cond) {
  if (cond) {
    throw new MyException(); // 反例：抛指针
  }
  throw new MyException(); // 反例：抛指针
}

void good_throw_obj(bool cond) {
  if (cond) {
    throw MyException(); // 正例：抛对象
  }
  throw MyException(); // 正例：抛对象
}

int main() {
  try {
    bad_throw_ptr(true);
  } catch (const MyException *) {
    // 为避免示例运行时泄漏，释放指针
  }

  try {
    good_throw_obj(false);
  } catch (const MyException &) {
  }

  return 0;
}
