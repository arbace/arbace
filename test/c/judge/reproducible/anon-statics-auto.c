/* queue 885: anon-statics.c's first version, the function's compound literals automatic: their addresses are no constants, so
   a static object's initializer cannot take them (C23 6.6, 6.7.10). gcc 15.2: "8:39: error: initializer element is not
   constant"; clang 23: "8:39: error: initializer element is not a compile-time constant" (the main host, 2026-12-21,
   data/885/answers-amd64.txt). ci refuses it alike (c.judge-test/auto-complit-static-init). */
static int *pa = (int[]){1, 2};
static int *pb = (int[]){3, 4};
static _Complex double z = (1.0 + 2.0i) * (3.0 + 4.0i);
static int f (void) { static int *a = (int[]){10}; static int *b = (int[]){20}; static int cnt = 7; return *a + *b + cnt++; }
int main (void)
{
  if (pa[1] != 2 || pb[0] != 3)
    return 1;
  if (__real__ z != -5.0 || __imag__ z != 10.0)
    return 2;
  if (f () != 37 || f () != 38)
    return 3;
  return 0;
}
