static int never(void) { return 0; }
int f(void)
# 40 "part.h" 1
{ return __builtin_LINE(); }
int g(void) { return __builtin_LINE(); }
