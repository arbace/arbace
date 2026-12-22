#if __has_builtin(__builtin_bit_cast) && __has_cpp_attribute(nodiscard) && __has_attribute(noinline)
int a;
#endif
static_assert(__has_builtin(__builtin_bit_cast), "");
