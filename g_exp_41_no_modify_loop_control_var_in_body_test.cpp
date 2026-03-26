// G.EXP.41-CPP:
// 避免在基本 for 循环的循环体中修改循环控制变量。
// 说明：clang-tidy 21.1.8
// 暂无可稳定覆盖该语义的内建检查，当前用例用于人工审查。
#include <vector>
int bad_modify_control_var_in_body() {
  int sum = 0;

  // 反例：在循环体内修改控制变量 i，导致循环行为异常。
  std::vector<int> v{0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
  for (int val : v) {
    val += 1; // 错误：修改了循环控制变量 val，影响循环行为。
  }
  return sum;
}

int good_no_modify_control_var_in_body() {
  int sum = 0;

  // 正例：控制变量仅由 for 迭代表达式维护。
  for (int i = 0; i < 10; ++i) {
    if ((i % 2) == 0) {
      sum += i;
      continue;
    }
    sum += i;
  }

  return sum;
}

int main() {
  return bad_modify_control_var_in_body() +
         good_no_modify_control_var_in_body();
}
