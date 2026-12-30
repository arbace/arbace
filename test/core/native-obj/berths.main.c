/* Our own writing. */
#include <stdio.h>
int tide = 3; int depth(int at) { return at * at + 1; } int berth(int), buoy(int), quayside(int), harbourmaster(int), dock(int), slipway(void);
int main(void) {
  for (int i = -1; i < 4; i++) { printf("%d %d %d %d ", berth(i), buoy(i), quayside(i), harbourmaster(i)); printf("%d ", dock(i)); printf("%d %d\n", slipway(), (int) ((unsigned long) &dock & 255)); }
  return 0; }
