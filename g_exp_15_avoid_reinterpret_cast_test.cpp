#include <cstdint>
#include <cstring>

// G.EXP.15-CPP:
// 避免使用 reinterpret_cast。

int bad_use_reinterpret_cast(void *raw_ptr) {
  // 反例：直接使用 reinterpret_cast 做不安全转换。
  int *ip = reinterpret_cast<int *>(raw_ptr);
  std::uintptr_t addr = reinterpret_cast<std::uintptr_t>(ip);

  if (ip != nullptr) {
    return *ip + static_cast<int>(addr & 1U);
  }
  return static_cast<int>(addr & 1U);
}

int good_without_reinterpret_cast(const std::uint32_t src) {
  // 正例：通过 memcpy 完成位表示复制，避免 reinterpret_cast。
  float f = 0.0F;
  std::memcpy(&f, &src, sizeof(float));

  std::uint32_t roundtrip = 0U;
  std::memcpy(&roundtrip, &f, sizeof(std::uint32_t));
  return static_cast<int>(roundtrip & 1U);
}

int main() {
  int x = 3;
  return bad_use_reinterpret_cast(&x) +
         good_without_reinterpret_cast(0x3F800000U);
}
