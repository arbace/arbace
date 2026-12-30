/* object-plain-strings.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int note(const char *s, int n) { int h = n; for (int i = 0; i <= n; i++) h = h * 31 + (unsigned char)s[i]; return h; }
int plain(int), nul(void), bytes(void), shared(void), same(void), walk(int), each(void), wide(void), apart(void);
int main(void) {
  printf("%d %d %d %d %d %d %d %d\n", plain(0), plain(1), nul(), bytes(), shared(), same(), each(), wide());
  for (int i = 0; i < 3; i++) printf("%d ", walk(i));
  printf("\n%d\n", apart());
  return 0;
}
