/* object-const-p-param.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef unsigned long size;
struct seal { char mark[24]; int kind; };
int seen; static unsigned long checked; static int calls;
void weigh(const void *p, size n) { (void) p; calls++; checked += n; }
int table(size n) { calls++; return (int) n; }
int counted(const char *card, size picks) { calls++; checked += picks; return (int) picks * 5 + card[2] % 4; }
int spare(size bales) { calls += 10; checked += bales; return (int) bales + 40; }
extern long by_number(char *, const char *), by_sizeof(char *, const struct seal *), by_enum(char *, const char *), by_local(char *, const char *), lined(char *, const char *),
  by_variable(char *, const char *, size), lined_variable(char *, const char *, size), by_choice(char *, const char *, int), lofts(size);
extern int makes(int), changes(int), by_pointer(const char *), fares(size), halves(int), floats(int), literals(void), beams(size, int), bares(const void *);
extern void calls_for(const void *);
int listeners; void ring(int n, const void *p) { calls++; checked += n + (p ? 100 : 0); }
static struct seal s = { "knots of a long card", 3 }; static char cloth[80];
#define ROW(e) do { calls = 0; checked = 0; long v = (e); printf("%s: %ld, %d calls of %lu\n", #e, v, calls, checked); } while (0)
int main(void)
{
	volatile int n = 7;
	ROW(by_number(cloth, s.mark)); ROW(by_sizeof(cloth, &s)); ROW(by_enum(cloth, s.mark + 1)); ROW(by_local(cloth, s.mark + 2)); ROW(lined(cloth, s.mark));
	ROW(by_variable(cloth, s.mark, n)); ROW(by_variable(cloth, s.mark, 0)); ROW(lined_variable(cloth, s.mark, n)); ROW(by_choice(cloth, s.mark, n)); ROW(by_choice(cloth, s.mark, 6));
	ROW(makes(n)); ROW(changes(n)); ROW(by_pointer(s.mark)); ROW(fares(n)); ROW(halves(n)); ROW(floats(n)); ROW(literals());
	ROW(beams(47, n)); ROW(beams(287, n)); ROW(beams(288, n)); ROW(beams(36863, n)); ROW(beams(36864, n)); ROW(lofts(n)); ROW(lofts(0));
	ROW((calls_for(s.mark), 0)); ROW((listeners = 1, calls_for(0), 0)); ROW(bares(cloth));
	for (int i = 0; i < 70; i++) putchar(cloth[i] ? cloth[i] : '.');
	printf("\n");
	return 0;
}
