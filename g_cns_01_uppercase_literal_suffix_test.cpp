// G.CNS.01-CPP:
// 禁止使用小写字母 l 作为数值型字面量后缀。

// 反例：使用小写 l 后缀
long bad_value = 10l;

// 正例：使用大写 L 后缀
long good_value = 10L;

int main() { return static_cast<int>(bad_value + good_value); }
