/* object-sites-guessed.c's harness. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct page { int used; char text[40]; int found; };
struct clerk { int wage; int (*work)(void *desk, void *paper); };
extern const struct clerk office[2];
int hand_in(int, void *, int), rows_in(unsigned long);
/* a desk is a word: how often the letter is in it */
int asked_for(void *desk, int letter) { int n = 0; for (const char *c = desk; *c; c++) n += *c == letter; return n; }
static int next_day(void *desk, void *paper) { printf("(%s %ld) ", (char *)desk, ((long *)paper)[0]); return (int)++((long *)paper)[1]; }
static const struct clerk own = { 5, next_day };
const struct clerk *late(void) { return &own; }
int main(void) {
  struct page p = { 11, "to be or not to be", -1 }, q = { 99, "0123456789012345678901234567890123456789", 7 };
  printf("%d", office[0].work("bookend", &p)); printf(" %d\n", p.found);
  printf("%d", office[0].work("9", &q)); printf(" %d\n", q.found);
  printf("%d %d", hand_in(0, "FMT", 10), hand_in(11, "FMT", 11)); printf(" %d\n", hand_in(12, "x", 4));
  printf("%d %d\n", rows_in(39), rows_in(400)); return 0; }
