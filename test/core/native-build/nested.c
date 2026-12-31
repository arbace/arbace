/* Our own writing: a program with a nested function (GNU C), which the object road refuses by name and `native-build` makes by node programs instead. */
#include <stdio.h>
int main(int n, char **v) {
  int sum = 0;
  void add(int k) { sum += k * n; }
  for (int i = 1; i < 5; i++) add(i);
  printf("%d of %s\n", sum, v[n - 1]);
  return sum & 63;
}
