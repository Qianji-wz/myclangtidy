// G.CTL.06-CPP:
// goto 语句只能向下跳转（当前 clang-tidy 用 avoid-goto 更严格：禁止所有
// goto）。

int loop_with_backward_goto(int n) {
  int i = 0;
start:
  ++i;
  if (i < n) {
    goto start; // 反例：向上跳转
  }
  return i;
}

int forward_goto_case(bool cond) {
  int x = 0;
  if (cond) {
    goto out; // 按 G.CTL.06 可接受（向下跳转），但 avoid-goto 仍会告警
  }
  x = 1;
out:
  return x;
}

int main() { return loop_with_backward_goto(2) + forward_goto_case(true); }
