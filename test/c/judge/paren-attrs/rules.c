/* queue 873: gcc 15.2's rules for mode and vector_size in a declarator's parentheses, as main found them */
typedef float v4 __attribute__((vector_size(16)));
int (__attribute__((mode(DI))) *p);
int *(__attribute__((mode(DI))) q);
float *(__attribute__((vector_size(16))) v);
float (__attribute__((vector_size(16))) *w);
float (__attribute__((vector_size(16))) a)[3];
float (__attribute__((vector_size(16))) f)(void);
float (__attribute__((vector_size(16))) twice)(v4 x) { return x + x; }
__attribute__((vector_size(16))) float plain(v4 x);
__attribute__((vector_size(16))) float plain(v4 x) { return x; }
int main(void)
{
  v4 y = {1, 2, 3, 4};
  if (!(sizeof *p == 8)) return 1;
  if (!(sizeof q == 8)) return 2;
  if (!(sizeof *q == 4)) return 3;
  if (!(sizeof v == 8)) return 4;
  if (!(sizeof w == 8)) return 5;
  if (!(sizeof *w == 16)) return 6;
  if (!(sizeof a == 48)) return 7;
  if (!(sizeof f() == 16)) return 8;
  y = twice(plain(y));
  if (y[3] != 8) return 9;
  return 0;
}
