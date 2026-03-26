#include <assert.h>
// #include"test.h"
// G.AST.02-C:
// 避免在代码中直接使用 assert()，统一通过项目断言宏封装。

#ifdef NDEBUG
#define PROJECT_ASSERT(cond) ((void)0)
#else
#define PROJECT_ASSERT(cond) assert(cond)
#endif

int bad_direct_assert_call(int value) {
  // 反例：直接使用 assert()
  assert(value > 0);
  return value;
}

int good_use_project_assert_macro(int value) {
  // 正例：统一使用项目断言宏。
  PROJECT_ASSERT(value > 0);
  return value;
}

int main(void) {
  return bad_direct_assert_call(1) +
         good_use_project_assert_macro(1);
}
