static int never(void) { return 0; }


# 100 "sub/other.h" 1 3
int f(void) { return __builtin_LINE(); }
static int never2(void) { return 0; } int g(void) { return __builtin_LINE(); }
const char *h(void) { return __builtin_FILE(); }
# 9 "main.c" 2
const char *k(void) { return __builtin_FILE(); }
