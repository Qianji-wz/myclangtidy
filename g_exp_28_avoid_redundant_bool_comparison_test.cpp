// G.EXP.28-CPP:
// bool 类型比较应避免多余的 == 或 !=。

bool bad_redundant_compare(bool flag) {
  // 反例：对 bool 与 true/false 做冗余比较。
  if (flag == true) {
    return true;
  }
  if (flag != false) {
    return true;
  }
  return false;
}

bool good_direct_bool_expr(bool flag) {
  // 正例：直接使用 bool 表达式。
  if (flag) {
    return true;
  }
  if (!flag) {
    return false;
  }
  return false;
}

int main() {
  bool a = true;
  bool b = false;
  return static_cast<int>(bad_redundant_compare(a)) +
         static_cast<int>(good_direct_bool_expr(b));
}
