#include <stdio.h>
typedef double under(int, int, int, int, double, double);
under lodge_two, lodge_4, lodge_5, lodge_6, lodge_7;
float lodge_duty(int, int, int, int, float);
int main(void) {
  static under *const all[] = { lodge_two, lodge_4, lodge_5, lodge_6, lodge_7 };
  for (int i = 0; i < 8; i++) {
    int a = i & 1 ? 9 : 2, c = i & 2 ? 8 : 3, d = i & 4 ? 90 : 5;
    printf("%d %.17g", i, (double)lodge_duty(a, 6, c, d, 1.1f + i));
    for (int k = 0; k < 5; k++) printf(" %.17g", all[k](a, 6, c, d, 1.5 + i, 2.25));
    puts("");
  }
  return 0;
}
