extern int printf(const char *, ...);
int coins = 3;
extern int (*const others[])(int);
int sums(int), loops(int), notes(int), attrs(int), traced(int), untraced(int), guarded(int), starts(int), named(int), turns(int), back(void), stands(void), spots(int), heres(void), rooms(int), manys(int), bigs(int);
long memos(int), fills(int, char *);
/* whether the call stands in the function's own body */
__attribute__((noinline)) int mark(int k) { unsigned long d = (const char *) __builtin_return_address(0) - (const char *) others[k]; return d < 400 && (k == 1 || d < 80); }
int fill(char *p, int n) { int i, s = 0; for (i = 0; i < n; i++) { p[i] = i * 7 + n; s += p[i]; } return s; }
int note(int a) { coins = coins * 5 + a; return coins & 0xffff; }
int main(void) {
  int i;
  for (i = -2; i < 9; i += 3) printf("%d %d %ld %d %d %d %d %d %d\n", sums(i), loops(i + 4), memos(i), notes(i), attrs(i), traced(i), untraced(i), guarded(i), starts(i));
  for (i = 0; i < 4; i++) printf("%d %d %d %d %d %d %d %d %d\n", named(i), turns(i), back(), stands(), spots(i), heres(), rooms(i * 9), manys(i), bigs(i * 1000));
  { char b[16] = "arbace's lodger"; for (i = 0; i < 8; i++) printf("%ld %d\n", fills(i, b), fill(b, 9)); }
  printf("%d\n", coins); return 0;
}
