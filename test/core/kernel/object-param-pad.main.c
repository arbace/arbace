#include <stdio.h>
#include <string.h>
struct coin { char side; int worth; };
void coins(int, int), bills(long), coins_of(struct coin *), coin_taken(struct coin);
void see(void *p, int n) { for (int i = 0; i < n; i++) printf("%02x", ((unsigned char *) p)[i]); printf("\n"); }
/* old bytes in the frame that the next call takes */
static __attribute__((noinline)) void old(int b) { volatile unsigned char s[3000]; for (int i = 0; i < 3000; i++) s[i] = b; }
int main(void) {
  struct coin c;
  for (int b = 0x5a; b < 0x100; b += 0x51) {
    old(b); coins(b & 15, 7 * b); old(b); bills(1000L * b);
    memset(&c, 0, sizeof c); c.side = 'c'; c.worth = b; old(b); coins_of(&c); old(b); coin_taken(c);
  }
  return 0;
}
