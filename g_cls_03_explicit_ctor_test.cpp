// G.CLS.03-CPP:
// 单参数构造函数应声明为 explicit。

// 反例：单参数构造函数未声明 explicit
class BadSingleParamCtor {
public:
  BadSingleParamCtor(int value) : value_(value) {}

  int value_;
};

// 正例：单参数构造函数声明为 explicit
class GoodSingleParamCtor {
public:
  explicit GoodSingleParamCtor(int value) : value_(value) {}

  int value_;
};

int main() {
  BadSingleParamCtor bad = 1; // 发生隐式转换，示例用于触发规则
  GoodSingleParamCtor good(1);

  (void)bad;
  (void)good;
  return 0;
}
