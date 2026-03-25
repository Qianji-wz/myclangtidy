// G.EXP.10-CPP:
// 不要在嵌套作用域中重用名称。

int bad_nested_reuse_name(int value) {
  int result = value;
  {
    // 反例：在嵌套作用域中重用名称 result
    int result = 10;
    return result;
  }
}

int good_no_reuse_name(int value) {
  int result = value;
  {
    int inner_result = 10;
    return result + inner_result;
  }
}

int main() { return bad_nested_reuse_name(1) + good_no_reuse_name(2); }
