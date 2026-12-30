extern int printf(const char *, ...);
extern int seen[8], at;
int f(int); int order(int); long nested(int); void store(int *, int); int narrow(int); int turns(int); int kept(int); long deep(int); void voids(int); int bytes(int); int again(int);
static int looks;
void look(int *p, int n) { for (int i = 0; i < n; i++) { looks = looks * 31 + p[i]; p[i] += i; } }
int main(void) {
  int a[6]; store(a, 6);
  printf("%d %d %ld %d %d %d %d\n", f(4), order(8), nested(5), narrow(0x7ffe), turns(9), kept(40), kept(1));
  for (int i = 0; i < 6; i++) printf("%d ", a[i]);
  voids(3);
  for (int i = 0; i < 8; i++) printf("%d ", seen[i]);
  printf("%d\n", at);
  for (int n = -3; n < 24; n += 3) printf("%ld %d ", deep(n), looks);
  printf("%ld %ld %d %d\n", deep(77), deep(2000), bytes(250), bytes(-9)); printf("%d %d\n", again(9), again(40)); return 0;
}
