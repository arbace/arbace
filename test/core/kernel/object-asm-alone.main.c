/* object-asm-alone.c's harness */
#include <stdio.h>
extern const int made_here, __start_kept_ints[], __stop_kept_ints[];
int main(void) {
  printf("made %d kept %d %d, %d ints\n", made_here, __start_kept_ints[0], __start_kept_ints[1], (int)(__stop_kept_ints - __start_kept_ints));
  return 0;
}
