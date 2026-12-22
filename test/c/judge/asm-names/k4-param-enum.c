#include <stdio.h>
static int plain(int v) { return v + 1; }
static int par_enum(enum { PK = 2 } k, int v) {
  int pl[PK] = {v};
  asm goto("jmp %l[y]" : : "m"(pl) : : y);
  return 0;
y:
  return plain(pl[0] + k - 2);
}
int main(void) { printf("%d\n", par_enum(2, 4)); return 0; }
