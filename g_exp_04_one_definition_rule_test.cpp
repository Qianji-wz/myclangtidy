#include "g_exp_04_odr_header.h"

// G.EXP.04-CPP:
// 遵循单一定义原则（One Definition Rule）。

int main() {
  g_odr_counter += bad_add_one(1);
  return good_add_one(kGoodConst);
}
