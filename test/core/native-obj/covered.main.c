#include <stdio.h>
int pace(int, unsigned short), apart(int), range(long), left(int), behind(int), entered(int), below(int);
int main(void) { int at = 0; for (int i = 0; i < 7; i++) printf("%d ", at = pace(at, i)); puts(""); long s = 0;
  for (int x = -20; x < 70; x++) { s = s * 31 + apart(x) + range(x) * 3 + left(x) * 5 + behind(x) * 7 + entered(x) * 11 + below(x) * 13; if (x % 9 == 0) printf("%d %d %d %d %d %d\n", apart(x), range(x), left(x), behind(x), entered(x), below(x)); }
  printf("%lx\n", s); return 0; }
