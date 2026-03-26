// G.EXP.10-CPP:
// 不要在嵌套作用域中重用名称（避免 shadow）。

#pragma clang diagnostic push
#pragma clang diagnostic warning "-Wshadow"

int bad_nested_reuse_name(int value) {
  int result = value;
  {
    // 反例：在嵌套作用域中重用 result，遮蔽外层同名变量。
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

#pragma clang diagnostic pop

int main() { return bad_nested_reuse_name(1) + good_no_reuse_name(2); }
