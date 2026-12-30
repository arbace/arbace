/* Our own writing. */
#include <stdio.h>
static int asked; static unsigned long sum; static char paper[200];
int measured(int width) { asked++; return width > 20 ? 20 : width; }
void counted(long n, int where) { asked++; sum = sum * 31 + n * 4 + where; }
int fixed(char *, const char *), running(char *, const char *, int), three(char *, const char *, int), rows(char *, const char *, const char *, int), by_local(char *, const char *);
int kinds(long), choices(long), chains(long, int), sorts(long), mores(long); long downs(long), twos(long, long), pluses(long, long);
#define SHOW(x) do { asked = 0; paper[0] = 0; long r = (long)(x); printf("%s = %ld, asked %d, %lu [%s]\n", #x, r, asked, sum, paper); } while (0)
int main(void) { SHOW(fixed(paper, "plum")); SHOW(running(paper, "plum", 5)); SHOW(running(paper, "plum", 31)); SHOW(three(paper, "quince", 4)); SHOW(rows(paper, "pear", "fig", 9)); SHOW(by_local(paper, "medlar"));
  SHOW(kinds(3)); SHOW(choices(3)); for (int i = 0; i < 4; i++) SHOW(chains(i, i));
  SHOW(sorts(2)); SHOW(mores(2)); SHOW(mores(50)); SHOW(downs(8)); SHOW(twos(5, 6)); SHOW(pluses(100, 6)); return 0; }
