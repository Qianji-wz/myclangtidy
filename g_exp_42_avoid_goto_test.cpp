// G.EXP.42-CPP:
// 避免使用 goto 语句。

int bad_use_goto(bool cond) {
  int value = 0;
  if (cond) {
    goto exit_label; // 反例：使用 goto 跳转
  }
  value = 42;
exit_label:
  return value;
}

int good_use_structured_control(bool cond) {
  if (cond) {
    return 0;
  }
  return 42;
}

int main() { return bad_use_goto(true) + good_use_structured_control(false); }
