/* object-bytes-parts.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#include <stdio.h>
typedef unsigned long bytes;
struct tile { short edge[2], glaze; };
struct wall { char owner[10]; long paid; short mortar[45]; int hooks; const char *deed; };
struct yard { int gate; struct tile heap[8]; long swept; struct wall *wall; } yards;
long street;
int reglazed(int), a_row(const struct yard *, struct wall *, int, int);
long signed_for(struct yard *), new_wall(const struct tile *, long *, int), old_wall(struct yard *, long *, int);
void asked(long *, struct yard *, int);
void no_room(bytes wanted, bytes room) { printf("[%lu for %lu] ", room, wanted); }
int main(void)
{
	static struct wall w = { "?", 60, .hooks = 3, .deed = "the miller" };
	static struct yard y = { .wall = &w };
	long told[7];
	for (int k = 0; k < 8; k++) y.heap[k] = yards.heap[k] = (struct tile){ { 20 * k, 3 - k }, 7 + k };
	printf("%d %d\n", reglazed(2), reglazed(-30));
	printf("%d ", a_row(&y, &w, 0, 14)); printf("%d ", a_row(&y, &w, 12, 16)); printf("%d\n", w.hooks);
	printf("%ld %.10s\n", signed_for(&y), w.owner);
	for (int k = 0; k < 10; k += 3) { asked(told, &y, k); for (int i = 0; i < 7; i++) printf("%ld%c", told[i], i < 6 ? ' ' : '\n'); }
	for (int many = 0; many < 16; many += 5) {
		long a[16] = { 0 }, b[16] = { 0 };
		printf("%ld", new_wall(&y.heap[3], a, many)); printf(" %ld:", old_wall(&y, b, many));
		for (int k = 0; k < many; k++) printf(" %ld/%ld", a[k], b[k]);
		printf("\n");
	}
	return 0;
}
