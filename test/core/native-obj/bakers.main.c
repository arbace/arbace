#include <stdio.h>
long trays(long, long), scoured(long, long), ovens(long, long), scales(long, long), hours(long, long), risen(long, long), swept(long, long);
static long rung;
long bell(long hour) { rung = rung * 5 + hour; return (rung >> 2) & 63; }
int main(void) { for (long n = 0; n < 7; n++) for (long s = -3; s < 5; s += 2) printf("%ld %ld: %ld %ld %ld %ld %ld %ld %ld\n", n, s, trays(n, s), scoured(n, s), ovens(n, s), scales(n, s), hours(n, s), risen(n, s), swept(n, s)); return 0; }
