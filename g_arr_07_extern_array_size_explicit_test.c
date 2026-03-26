// G.ARR.07-C:
// 声明一个带有外部链接的数组时，必须显式指定它的大小。
// 说明：clang-tidy 21.1.8 暂无直接内建检查项，当前用例用于规范示例与人工审查。

// 反例：外部链接数组声明未显式给出大小。
extern const int g_bad_numbers[];

//正例：外部链接数组声明显式给出大小。
extern const int g_good_numbers[3];

const int g_bad_numbers[] = {1, 2, 3};
const int g_good_numbers[3] = {4, 5, 6};

int sum_bad(void) {
  return g_bad_numbers[0] + g_bad_numbers[1] + g_bad_numbers[2];
}

int sum_good(void) {
  return g_good_numbers[0] + g_good_numbers[1] + g_good_numbers[2];
}

int main(void) {
  return sum_bad() + sum_good();
}
