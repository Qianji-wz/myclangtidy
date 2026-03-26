#include <assert.h>
#include <stddef.h>

// G.AST.03-C:
// 禁止用断言检测程序在运行期间可能导致的错误，可能发生的错误要用错误处理代码来处理。
// 说明：该条主要依赖代码审查约束；clang-tidy 21.1.8 暂无直接内建检查项。

int bad_divide_with_runtime_assert(int numerator, int denominator) {
  // 反例：用 assert 检查运行期可能出现的错误条件。
  assert(denominator != 0);
  return numerator / denominator;
}

int good_divide_with_error_handling(int numerator, int denominator, int *out) {
  if (out == NULL) {
    return -2;
  }
  if (denominator == 0) {
    *out = 0;
    return -1;
  }

  *out = numerator / denominator;
  return 0;
}

const char *bad_index_with_runtime_assert(const char *arr[], int len, int idx) {
  // 反例：运行期索引边界使用 assert。
  assert(arr != NULL);
  assert(idx >= 0 && idx < len);
  return arr[idx];
}

const char *good_index_with_error_handling(const char *arr[], int len, int idx) {
  if (arr == NULL || len <= 0) {
    return NULL;
  }
  if (idx < 0 || idx >= len) {
    return NULL;
  }
  return arr[idx];
}

int main(void) {
  const char *values[] = {"A", "B", "C"};
  int result = 0;

  int rc = good_divide_with_error_handling(10, 2, &result);
  if (rc != 0) {
    return rc;
  }

  return bad_divide_with_runtime_assert(10, 2) + result +
         (int)(good_index_with_error_handling(values, 3, 1)[0]) +
         (int)(bad_index_with_runtime_assert(values, 3, 1)[0]);
}
