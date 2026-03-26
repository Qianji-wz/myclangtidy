// G.EXP.37-CPP:
// switch 语句要有 default 分支；并约定 default 放在最后一个分支。

int bad_missing_default(int v) {
  // 反例：缺少 default 分支（可由 clang-tidy 自动检查）。
  switch (v) {
  case 0:
    return 10;
  case 1:
    return 20;
  }
  return -1;
}

int bad_default_not_last(int v) {
  // 反例：default 不是最后一个分支（当前 clang-tidy 无现成检查，需人工审查）。
  switch (v) {
  default:
    return -1;
  case 0:
    return 10;
  case 1:
    return 20;
  }
}

int good_default_last(int v) {
  // 正例：包含 default，且 default 在最后。
  switch (v) {
  case 0:
    return 10;
  case 1:
    return 20;
  default:
    return -1;
  }
}

int main() {
  return bad_missing_default(2) + bad_default_not_last(2) +
         good_default_last(2);
}
