// G.ERR.10-CPP:
// 使用 noexcept 声明的构造函数初始化全局和线程局部变量。

struct BadInitType {
  BadInitType() noexcept(false) {}
};

struct GoodInitType {
  GoodInitType() noexcept {}
};

// 反例：全局/线程局部对象使用可能抛异常的构造函数。
BadInitType g_bad;
thread_local BadInitType tls_bad;

// 正例：全局/线程局部对象使用 noexcept 构造函数。
GoodInitType g_good;
thread_local GoodInitType tls_good;

int main() { return 0; }
