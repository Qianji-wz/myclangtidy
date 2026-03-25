// G.CLS.11-CPP:
// 在派生类中重写虚函数时禁止重新定义缺省参数值。

struct BaseWithDefault {
  virtual void process(int level = 1) { (void)level; }
};

// 反例：重写时重新定义默认参数
struct BadDerivedWithDefault : BaseWithDefault {
  void process(int level = 2) override { (void)level; }
};

// 正例：重写时不定义默认参数
struct GoodDerivedNoDefault : BaseWithDefault {
  void process(int level) override { (void)level; }
};

int main() {
  BadDerivedWithDefault bad;
  GoodDerivedNoDefault good;

  bad.process(2);
  good.process(3);
  return 0;
}
