/* object-arm-kept.c's caller: what each function wrote into the harbour's log, and gave. Arbace's own, EPL-1.0. */
#include <stdio.h>
int lock(long, long *), quay(long), buoy(long), depth(long), chart(long), ebb(long), tow(long, int), row(long, int), reef(long), mast(long), keel(long), crew(long, unsigned);
int log_of(int line) { printf(" %d", line); return 100 + line; }
#define SAY(call) do { int got; printf("%s:", #call); got = call; printf(" gave %d\n", got); } while (0)
int main(void)
{
	long berth = 5;
	for (long n = 3; n < 5; n++) {
		SAY(quay(n)); SAY(buoy(n)); SAY(depth(n)); SAY(chart(n)); SAY(ebb(n));
		SAY(tow(n, 0)); SAY(tow(n, 1)); SAY(row(n, 3)); SAY(reef(n)); SAY(mast(n)); SAY(keel(n));
		SAY(crew(n, 4)); SAY(crew(n, 6));
	}
	SAY(lock(4, &berth)); printf("%ld\n", berth);
	return 0;
}
