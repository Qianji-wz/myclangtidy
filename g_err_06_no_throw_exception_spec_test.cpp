// G.ERR.06-CPP:
// 禁止给函数加 throw 异常说明（旧式异常规范），应改用 noexcept。

class LegacyApi {
public:
  // 反例：旧式异常说明 throw()
  void doWork() throw() {}

  // 正例：使用 noexcept
  void doSafeWork() noexcept {}
};

// 反例：旧式异常说明 throw()
void bad_free_function() throw() {}

// 正例：使用 noexcept
void good_free_function() noexcept {}

int main() {
  LegacyApi api;
  api.doWork();
  api.doSafeWork();
  bad_free_function();
  good_free_function();
  return 0;
}
