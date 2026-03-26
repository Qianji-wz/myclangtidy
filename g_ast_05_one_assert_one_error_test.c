#include <assert.h>

// G.AST.05-C:
// 一个断言只用于检查一个错误。
// 说明：clang-tidy 21.1.8 暂无直接内建检查项，当前用例用于规范示例与人工审查。

#ifdef NDEBUG
#define PROJECT_ASSERT(cond) ((void)0)
#else
#define PROJECT_ASSERT(cond) assert(cond)
#endif

int bad_one_assert_checks_multiple_errors(int *buffer, int length) {
    // 反例：一个断言同时检查两个潜在错误（空指针 + 长度非法）。
    PROJECT_ASSERT(buffer != 0 && length > 0);

    return length;
}

int good_one_assert_one_error(int *buffer, int length) {
    // 正例：每个断言仅检查一个错误条件。
    PROJECT_ASSERT(buffer != 0);
    PROJECT_ASSERT(length > 0);
    return length;
}
// TODO(do something)

int test() { return 0; }
int main(void) {
    int value = 1;
    int i = 1;
    i = i++;

    int a = 1, b = 2, c = 3;
    switch (i) {
    case 0:
        i = 1;
        break;
    default:
        i = 2;
        break;
    }

    return bad_one_assert_checks_multiple_errors(&value, 1) + good_one_assert_one_error(&value, 1) + test() + test() +
           good_one_assert_one_error(&value, 1) + good_one_assert_one_error(&value, 1) +
           good_one_assert_one_error(&value, 1);
}
