/* Our own writing. */
#include <stdio.h>
int lamps[4][3] = {{1, 1, 1}, {1, 1, 0}, {1, 0, 1}, {0, 1, 1}};
int walk(int track, int lamp) { return track * 2 + lamp; }
int ride(int track, int lamp) { return track * 7 - lamp; }
int from_the_box(int), on_foot(int, unsigned), crew(int);
extern int *__start_wired[], *__stop_wired[];
int main(void) {
  for (int i = 0; i < 5; i++) { printf("%d %d %d,", from_the_box(i), on_foot(i, i), crew(i)); lamps[1][2] = i; }
  int n = 0, sum = 0;
  for (int **w = __start_wired; w < __stop_wired; w++) { n++; sum += *w - &lamps[0][0]; }
  printf(" %d lamps wired, %d\n", n, sum);
  return 0;
}
