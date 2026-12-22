/* queue 873: what gcc's attributes mean after a declarator's `(`: the type's at that point, or the declaration's */
typedef float v4 __attribute__((vector_size(16)));
char (__attribute__((aligned(16))) c1);
char (__attribute__((aligned(16))) *pc);
char *(__attribute__((aligned(32))) ppc);
float (__attribute__((vector_size(16))) v);
float (__attribute__((vector_size(16))) *pv);
int (__attribute__((mode(QI))) q);
int (__attribute__((mode(DI))) *pd);
typedef char (__attribute__((aligned(8))) ac);
struct s { char a; char (__attribute__((aligned(8))) b); int (__attribute__((packed)) c); char d; int e __attribute__((packed)); };
extern int (__attribute__((weak)) missing);
int real(int a) { return a + 1; }
extern int (__attribute__((alias("real"))) other)(int);
void (__attribute__((noreturn)) *die)(int);
static int (__attribute__((unused)) nobody)(void) { return 3; }
int main(void)
{
  v4 w = {1, 2, 3, 4};
  if (__alignof__(c1) != 16 || sizeof c1 != 1) return 1;
  if (sizeof pc != 8 || __alignof__(pc) != 8 || __alignof__(*pc) != 16) return 2;
  if (__alignof__(ppc) != 32) return 3;
  if (sizeof v != 16 || sizeof pv != 8 || sizeof *pv != 16) return 4;
  pv = &w;
  v = *pv + *pv;
  if (v[2] != 6) return 5;
  if (sizeof q != 1 || sizeof pd != 8 || sizeof *pd != 8) return 6;
  if (_Alignof(ac) != 8) return 7;
  if (__builtin_offsetof(struct s, b) != 8 || __builtin_offsetof(struct s, c) != 12 || __builtin_offsetof(struct s, e) != 17) return 8;
  if (&missing) return 9;
  if (other(1) != 2) return 10;
  if (die) return 11;
  return 0;
}
