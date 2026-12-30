/* Our own writing. */
#include <stdio.h>
typedef unsigned long ul; struct pair { ul a, b; }; struct big { ul a[3]; };
long sum(int, ...), wide(const char *, ...), seven(int, int, int, int, int, int, int, ...), twice(int, ...); int put(char *, ul, const char *, ...); struct big back(ul, ...);
int main(void) {
  char b[80]; int q = -9; struct pair p = { 70, 8 }; struct big g = { { 1, 2, 3 } };
  printf("%ld %ld %ld\n", sum(0), sum(3, 1, -2, 3), sum(9, 1, 2, 3, 4, 5, 6, 7, 8, -9));
  printf("%ld %ld\n", wide("culp", 300, 4000000000u, -1l, &q), wide("l2l2l2l3cl", 1l, p, 2l, p, 3l, p, 4l, g, -5, 1l << 40));
  int r = put(b, sizeof b, "%s-%d-%lu-%c-%x-%d-%s", "ab", -3, 1ul << 33, 'z', 255, 12, "end"); printf("%d %s\n", r, b);
  printf("%ld %ld\n", seven(1, 2, 3, 4, 5, 6, 7, 8l, -9), twice(3, 5l, 6l, 7, 8)); struct big k = back(1, 2ul, 3ul); printf("%lu %lu %lu\n", k.a[0], k.a[1], k.a[2]);
}
