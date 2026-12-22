/* queue 873: vector_size and mode on a pointer, an array and a parameter in every position */
typedef int v4 __attribute__((vector_size(16)));
int *p __attribute__((vector_size(16)));
__attribute__((vector_size(16))) int *q;
int a[2] __attribute__((vector_size(16)));
int *m __attribute__((mode(DI)));
long byname(long n, __attribute__((mode(DI))) int x) { return n + sizeof x; }
long kr(x) int (__attribute__((mode(QI))) x); { return sizeof x; }
int vpar(int (__attribute__((vector_size(16))) v)) { return v[3] + (int)sizeof v; }
int un(__attribute__((mode(DI))) int);
int main(void)
{
  v4 w = {1, 2, 3, 4};
  if (sizeof p != 8 || sizeof *p != 16 || sizeof *q != 16) return 1;
  if (sizeof a != 32 || sizeof a[0] != 16) return 2;
  if (sizeof *m != 4) return 3;
  if (byname(1, 1l << 40) != 9) return 4;
  if (kr(3) != 1) return 5;
  if (vpar(w) != 20) return 6;
  if (_Generic(&un, int (*)(int): 1, int (*)(long): 0, default: 2)) return 7;
  return 0;
}
