// G.CLS.12-CPP:
// 在重写虚函数时应明确指定 override 或 final。

struct Base {
  virtual void run() {}
  virtual int calc(int x) { return x; }
};

// 反例：重写虚函数但未标注 override/final
struct BadDerived : Base {
  void run() {}
  int calc(int x) { return x + 1; }
};

// 正例1：使用 override
struct GoodDerivedOverride : Base {
  void run() override {}
  int calc(int x) override { return x + 2; }
};

// 正例2：使用 final
struct GoodDerivedFinal : Base {
  void run() final {}
  int calc(int x) final { return x + 3; }
};

int main() {
  BadDerived bad;
  GoodDerivedOverride good1;
  GoodDerivedFinal good2;

  return bad.calc(1) + good1.calc(1) + good2.calc(1);
}
