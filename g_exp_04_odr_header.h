#ifndef G_EXP_04_ODR_HEADER_H
#define G_EXP_04_ODR_HEADER_H

// G.EXP.04-CPP 反例：在头文件中定义非 inline 函数与变量，可能导致 ODR 问题。
int g_odr_counter = 0;

int bad_add_one(int v) { return v + 1; }

// 正例：在头文件中使用 inline 或 constexpr。
inline int good_add_one(int v) { return v + 1; }

constexpr int kGoodConst = 42;

#endif
