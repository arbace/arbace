#include <stdio.h>
static int f(int x) {
  switch (x) { case 1 ... 3: return 10; case 4: return 20; default: return 30; }
}
int main() { printf("%d %d %d %d\n", f(1), f(2), f(4), f(9)); return 0; }
