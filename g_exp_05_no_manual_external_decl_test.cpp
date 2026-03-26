#include "g_exp_05_external_interface.h"

// G.EXP.05-CPP:
// 禁止通过声明的方式引用外部函数接口和变量。
// 说明：clang-tidy 21.1.8 暂无直接内建检查项，当前用例用于规范示例与人工审查。

// 反例：在使用点手写 extern 声明引用外部接口/变量。
extern const int bad_ext_value;
extern int bad_ext_add(int a, int b);

int use_bad_manual_extern() { return bad_ext_add(1, 2) + bad_ext_value; }

// 正例：通过统一头文件引入外部接口/变量声明。
int use_good_header_interface() { return ext_add(3, 4) + g_ext_value; }

// 为了让示例可编译，这里给出定义。
const int g_ext_value = 10;
int ext_add(int a, int b) { return a + b; }

const int bad_ext_value = 20;
int bad_ext_add(int a, int b) { return a + b; }

int main() { return use_bad_manual_extern() + use_good_header_interface(); }
