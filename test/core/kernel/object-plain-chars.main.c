/* object-plain-chars.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
int kind(const char *), wider(const char *), label(char), whole(int), marks(const unsigned char *, signed char);
int main(void) {
  for (int i = 0; i < 256; i++) { char s[2] = { (char)i, 0 }; printf("%d %d %d %d %d\n", kind(s), wider(s), label((char)i), whole(i + (i & 3) * 256), marks((unsigned char *)s, (signed char)i)); }
  printf("%d\n", whole(-1));
  return 0;
}
