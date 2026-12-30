/* Beside object-sites-stored.c. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct hive { int bees; long *tray, *lid; };
long *tray_of(unsigned long bytes) { printf("[%lu]", bytes); return calloc(1, 2048); }
void wax(long *tray, const long *with, unsigned long bytes) { memcpy(tray, with, bytes); }
void smoke(void) { printf("[smoke]"); }
void tray_too_small(void) { printf("too small\n"); }
long emptied(struct hive *, const long *), asked_emptied(const long *, struct hive *), in_summer(struct hive *, const long *, int), smoked(struct hive *, const long *), one_of_two(struct hive *, const long *, int);
int main(void)
{
	long with[64], first[64];
	struct hive h = { 700, first, 0 };
	for (int k = 0; k < 64; k++) { with[k] = 5 * k - 60; first[k] = k * k; }
	printf(" %ld", emptied(&h, with)); printf(" %ld", emptied(&h, first));
	printf(" %ld", asked_emptied(with, &h)); h.bees = 0; printf(" %ld", asked_emptied(first, &h)); printf(" %ld\n", h.tray[31]);
	printf(" %ld", in_summer(&h, first, 0)); printf(" %ld", in_summer(&h, with, 1)); printf(" %ld", smoked(&h, first));
	printf(" %ld", one_of_two(&h, with, 0)); printf(" %ld\n", one_of_two(&h, first, 1));
	return 0;
}
