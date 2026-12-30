/* Our own writing. */
#include <stdio.h>
#include <stdlib.h>
_Bool lit(int door) { return door % 3 == 1; }
_Bool shut(int door) { return door % 5 > 2; }
long bell(int door) { printf("ding %d ", door); return door * 3 + 1; }
long rounds(int), less(long, long);
int main(void) {
  for (int i = 0; i < 13; i += 4) printf("%ld\n", rounds(i));
  static const long at[] = { 0, 1, -1, 5 };
  for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) printf("%ld\n", less(at[i], at[j]));
  return 0;
}
