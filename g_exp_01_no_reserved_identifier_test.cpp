// G.EXP.01-CPP:
// 不要声明或定义保留标识符。

// 反例：以下名称形态属于保留标识符（实现保留）。
const int _badGlobal = 1;
const int __badInternal = 2;

int bad_name_use(int value)
{
    int _badLocal = value;
    return _badLocal + __badInternal + _badGlobal;
}

// 正例：使用普通业务标识符。
const int good_global_counter = 3;

int good_name_use(int value)
{
    int local_value = value;
    return local_value + good_global_counter;
}

int main() { return bad_name_use(1) + good_name_use(2); }
