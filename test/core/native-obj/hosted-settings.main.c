/* Our own writing: the caller of hosted-settings.c. */
#include <stdio.h>
#include <string.h>
typedef __int128 W; typedef unsigned __int128 U; typedef long double L; extern _Bool on[12]; extern struct { _Bool a : 1, b : 1; unsigned level : 5; _Bool c; } knob; extern unsigned char low[4]; extern signed char slow; extern unsigned short half; extern int word; extern unsigned uword; extern long whole; extern unsigned long top; extern W both; extern U other; extern L wide[9]; int asked(int);
int main(void) { for (int i = 0; i < 12; i++) printf("%d", on[i]); printf(" %d %d %d %d\n%d %d %d %d %d %d %d %u %ld %lu\n", knob.a, knob.b, knob.level, knob.c, low[0], low[1], low[2], low[3], slow, half, word, uword, whole, top);
  printf("%ld %ld %ld %ld\n", (long) (both >> 64), (long) both, (long) (other >> 64), (long) other); for (int i = 0; i < 9; i++) { unsigned long u[2] = { 0, 0 }; memcpy(u, &wide[i], __LDBL_MANT_DIG__ == 64 ? 10 : 16); printf("%016lx %016lx\n", u[1], u[0]); }
  printf("%d %d %d %d\n", asked(0), asked(1), asked(2), asked(3)); return 0; }
