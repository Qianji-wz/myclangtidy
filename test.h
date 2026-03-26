#ifdef assert
#undef assert
#define assert(cond) _Static_assert(0, "Direct use of assert() is forbidden; use PROJECT_ASSERT instead.")
#endif