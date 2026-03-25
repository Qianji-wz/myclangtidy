#include <stdexcept>

// G.ERR.03-CPP:
// 应以左值引用形式捕获异常。

void throw_exception() { throw std::runtime_error("boom"); }

int bad_catch_by_value() {
  try {
    throw_exception();
  } catch (std::runtime_error e) { // 反例：按值捕获
    return static_cast<int>(e.what()[0]);
  }
  return 0;
}

int good_catch_by_lvalue_ref() {
  try {
    throw_exception();
  } catch (const std::runtime_error &e) { // 正例：按左值引用捕获
    return static_cast<int>(e.what()[0]);
  }
  return 0;
}

int main() { return bad_catch_by_value() + good_catch_by_lvalue_ref(); }
