#include <stdio.h>
#include <string.h>
unsigned long s[4]; void wind(void *, unsigned long); int knotted(void *, unsigned long), same(void *, unsigned long);
int main(void) {
  for (int i = 0; i < 12; i++) {
    memset(s, i, sizeof s); ((unsigned char *)s)[8 + (i & 7)] = 3 + (i & 1); ((unsigned char *)s)[9] = 9; ((unsigned char *)s)[10] = i & 2;
    wind(s, i); printf("%lx %d %d\n", s[0], knotted(s, i), same(s, i));
  }
}
