#define HAS(x) __has_builtin(x)
int a;
static_assert(!HAS(__builtin_arbace_unrecorded_401), "");
