#include <exception>

// G.ERR.01-CPP:
// 只使用 std::exception 的派生类作为异常对象。

// 反例：非 std::exception 派生类型
struct BadExceptionType {
  int code{0};
};

// 正例：std::exception 派生类型
struct GoodExceptionType : std::exception {
  const char *what() const noexcept override { return "good"; }
};

int main() {
  try {
    throw BadExceptionType{}; // 反例：应触发告警
  } catch (const BadExceptionType &) {
  }

  try {
    throw GoodExceptionType{}; // 正例：不应触发此规则告警
  } catch (const std::exception &) {
  }

  return 0;
}
