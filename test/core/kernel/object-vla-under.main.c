/* object-vla-under.c's calls. Arbace's own, EPL-1.0. */
#include <stdio.h>
int say(int k) { printf(" says %d", k); return k; }
int twice(int), fixed(int), listed(int), given(int), typed(int), cast(int), bytes(int), turns(int), plain(int), unasked(int);
int main(void) {
  int (*const f[])(int) = { twice, fixed, listed, given, typed, cast, bytes, turns, plain, unasked };
  for (int i = 0; i < 10; i++) for (int k = 0; k < 3; k++) printf(" = %d\n", f[i](k));
  return 0;
}
