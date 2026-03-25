// G.CLS.07-CPP:
// 多态基类中的拷贝构造/拷贝赋值/移动构造/移动赋值应为非 public 或 delete。

// 反例：多态基类把拷贝与移动相关函数全部声明为 public。
class BadPolyBase {
public:
  virtual ~BadPolyBase() = default;
  BadPolyBase() = default;
  BadPolyBase(const BadPolyBase &) = default;
  BadPolyBase &operator=(const BadPolyBase &) = default;
  BadPolyBase(BadPolyBase &&) = default;
  BadPolyBase &operator=(BadPolyBase &&) = default;

  int value_{0};
};

class BadDerived : public BadPolyBase {
public:
  int extra_{1};
};

// 用值传递制造对象切片场景（用于触发 cppcoreguidelines-slicing）
void consume_by_value(BadPolyBase base) { (void)base; }

// 正例：多态基类禁用拷贝与移动。
class GoodPolyBase {
public:
  virtual ~GoodPolyBase() = default;
  GoodPolyBase() = default;

  GoodPolyBase(const GoodPolyBase &) = delete;
  GoodPolyBase &operator=(const GoodPolyBase &) = delete;
  GoodPolyBase(GoodPolyBase &&) = delete;
  GoodPolyBase &operator=(GoodPolyBase &&) = delete;

};

class GoodDerived : public GoodPolyBase {};

int main() {
  BadDerived bad;
  consume_by_value(bad);

  GoodDerived good;
  (void)good;
  return 0;
}
