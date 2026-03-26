// G.EXP.16-CPP:
// 避免使用 const_cast。

int bad_use_const_cast(const int *in_ptr) {
  // 反例：去掉 const 限定后再访问。
  int *modifiable = const_cast<int *>(in_ptr);
  if (modifiable != nullptr) {
    return *modifiable;
  }
  return 0;
}

int good_readonly_access(const int *in_ptr) {
  // 正例：保持 const 语义，只做只读访问。
  if (in_ptr != nullptr) {
    return *in_ptr;
  }
  return 0;
}

int good_modify_copy(const int *in_ptr) {
  // 正例：需要修改时，拷贝到本地变量后修改。
  int local = (in_ptr != nullptr) ? *in_ptr : 0;
  local += 1;
  return local;
}

int main() {
  const int value = 7;
  return bad_use_const_cast(&value) + good_readonly_access(&value) +
         good_modify_copy(&value);
}
