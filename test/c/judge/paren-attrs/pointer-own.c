/* queue 873: aligned and vector_size after a `*` and in parentheses, as gcc 15.2 takes them (main, 2026-12-20) */
struct star { char c; int *__attribute__((aligned(16))) p; };
int *__attribute__((aligned(32))) p;
int *__attribute__((vector_size(16))) v;
int (__attribute__((aligned(8), aligned(32))) t1);
int (__attribute__((aligned(32), aligned(8))) t2);
int (__attribute__((aligned(32))) (__attribute__((aligned(8))) t3));
struct dec { char a; int (__attribute__((aligned(2))) b); };
struct bits { char c; int (__attribute__((aligned(16))) x) : 3; char d; };
int main(void)
{
  if (__builtin_offsetof(struct star, p) != 16) return 1;
  if (__alignof__(p) != 32) return 2;
  if (sizeof *v != 16) return 3;
  if (__alignof__(t1) != 32 || __alignof__(t2) != 8 || __alignof__(t3) != 8) return 4;
  if (sizeof(struct dec) != 6) return 5;
  if (__builtin_offsetof(struct bits, d) != 17 || sizeof(struct bits) != 32) return 6;
  return 0;
}
