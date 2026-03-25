#include <exception>
#include <iostream>
#include <stdexcept>
// G.ERR.04-CPP:
// 多个 catch 子句时，前者不能隐藏后者。
// 当前工具链下可稳定触发的反例：catch(...) 放在非最后位置。

// 定义异常继承链
class GranularException : public std::runtime_error {
public:
  using std::runtime_error::runtime_error;
};

class CriticalException : public GranularException {
public:
  using GranularException::GranularException;
};

void bad_example() {
  try {
    throw CriticalException("Critical system failure!");
  }
  // 错误：基类在前，会拦截所有派生类异常
  catch (const std::runtime_error &e) {
    std::cout << "Caught by base: " << e.what() << std::endl;
  }
  // 这里的代码永远不会执行，Clang-Tidy 会在此处报错
  catch (const CriticalException &e) {
    std::cout << "Caught specific: " << e.what() << std::endl;
  } catch (...) {
    std::cout << "Unknown exception" << std::endl;
  }
}

void good_example() {
  try {
    throw CriticalException("Critical system failure!");
  }
  // 1. 最具体的派生类放在最前面
  catch (const CriticalException &e) {
    std::cout << "Handled specific critical error: " << e.what() << std::endl;
  }
  // 2. 稍微宽泛的中间层
  catch (const GranularException &e) {
    std::cout << "Handled granular error: " << e.what() << std::endl;
  }
  // 3. 基础库异常类
  catch (const std::runtime_error &e) {
    std::cout << "Handled runtime error: " << e.what() << std::endl;
  }
  // 4. 最后才是兜底的万能捕获
  catch (...) {
    std::cout << "Handled unexpected exception" << std::endl;
  }
}

int main() {
  good_example();
  bad_example();
}
