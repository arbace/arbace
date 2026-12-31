/* Our own writing: labels.c's other side. An address itself is no two compilers' the same: what holds of each is printed. */
#include <stdio.h>
typedef unsigned long word;
extern word here(void), past(int), stop(int, int), dry(int);
extern long between(int);
extern int lands(int);
extern volatile int seen;
/* whether A lies in the first 4 KB of the function F */
static int in(word a, word f) { return a >= f && a - f < 4096; }
int main(void)
{
	printf("here %d, past %d\n", in(here(), (word)here), in(past(1), (word)past + 9));
	for (int line = 0; line < 2; line++)
		printf("%d: %d %d %d %d\n", line, in(stop(line, 0), (word)stop), stop(line, 0) == stop(line, 1), stop(line, 0) == stop(line, 2), stop(line, 4) - stop(line, 0) == line + 1);
	printf("%d %d %lu %lu\n", stop(0, 1) == stop(1, 1), stop(0, 1) == stop(2, 1), stop(6, 0), stop(4, 0));
	stop(1, 3); printf("%lu %d\n", stop(1, 1), stop(0, 1) == stop(0, 0));
	long d = between(0); printf("%d %ld %ld\n", d != 0 && d < 4096 && d > -4096, between(6), between(4));
	printf("dry %d %d %lu\n", dry(0) != 0, in(dry(1), (word)dry), dry(6));
	seen = 3; printf("%d %d %d %d\n", lands(0), lands(101), lands(8), lands(109));
	return 0;
}
