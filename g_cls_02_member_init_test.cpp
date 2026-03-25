// G.CLS.02-CPP:
// 成员变量优先使用声明时初始化，或在构造函数初始化列表中初始化。

// 反例：未在声明处或初始化列表中初始化 data_
class BadMemberInit {
public:
  BadMemberInit() {}

  int data_;
};

// 正例1：声明时初始化
class GoodMemberInitInClass {
public:
  int data_{0};
};

// 正例2：构造函数初始化列表初始化
class GoodMemberInitCtorList {
public:
  GoodMemberInitCtorList() : data_(0) {}

  int data_;
};

int main() {
  BadMemberInit bad;
  GoodMemberInitInClass good1;
  GoodMemberInitCtorList good2;

  (void)bad;
  (void)good1;
  (void)good2;
  return 0;
}
