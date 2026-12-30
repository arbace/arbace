/* a64-const.c's harness, plain C (doc/core/SPEC.md §15.70): what the calls give, and what the statements left in their sections, each entry named once and in order, for
   how often a statement stands in the code is the compiler's. a64-const.out is gcc 15.2.0's. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct shelf { char label[8]; int cups[14]; };
extern struct shelf shelves[2];
unsigned long fields(unsigned long), middles(unsigned long), lows(unsigned long, int);
int cups(void), overs(int);
void fill(int);
long own_at(void);
extern unsigned char __start_cut_fields[], __stop_cut_fields[];
extern long __start_asked[], __stop_asked[];
int main(void) {
  unsigned long v = 0xfedcba9876543210ul;
  printf("fields %lu, middles %lu, lows %lu %lu\nin the section:", fields(v), middles(v), lows(v, 9), lows(v, 64));
  for (int k = 0; k < 65 * 65; k++) { int seen = 0; for (unsigned char *p = __start_cut_fields; p < __stop_cut_fields; p += 2) seen |= p[0] * 65 + p[1] == k; if (seen) printf(" %d:%d", k / 65, k % 65); }
  printf("\ncups %d", cups()); fill(9); printf(" %d\novers %d %d %d %d\nasked:", cups(), overs(3), overs(9), overs(59), overs(60));
  long at[3] = { own_at(), (long)&shelves[0], (long)&shelves[1] }; int known = 0;
  for (int s = 0; s < 3; s++) for (int o = 0; o < (int)sizeof(struct shelf); o++) { int seen = 0; for (long *p = __start_asked; p < __stop_asked; p++) seen += *p == at[s] + o; known += seen; if (seen) printf(" %d+%d", s, o); }
  printf("\nof no shelf: %d\n", (int)(__stop_asked - __start_asked) - known);
  return 0;
}
