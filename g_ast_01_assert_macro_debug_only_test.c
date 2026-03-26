#include <assert.h>
#include <stdlib.h>

// G.AST.01-C:
// 断言必须使用宏定义，且只能在调试版本中生效。
// 说明：assert 本身是宏，定义 NDEBUG 时会被编译为空；
// 因此断言表达式不得包含副作用。

#ifdef NDEBUG
#define PROJECT_ASSERT(cond) ((void)0)
#else
#define PROJECT_ASSERT(cond) assert(cond)
#endif

int bad_assert_with_side_effect(int value) {
  // 反例：断言表达式包含副作用，Release(NDEBUG) 下副作用会消失。
  PROJECT_ASSERT(++value > 0);
  return value;
}

int good_assert_without_side_effect(int value) {
  // 正例：断言表达式不含副作用。
  PROJECT_ASSERT(value > 0);
  return value;
}

int bad_no_assert_macro(int value) {
  // 反例：未使用断言宏（需人工审查约束）。
  if (value <= 0) {
    abort();
  }
  return value;
}

int main(void) {
  return bad_assert_with_side_effect(1) +
         good_assert_without_side_effect(1) +
         bad_no_assert_macro(1);
}
