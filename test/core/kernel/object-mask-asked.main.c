// The harness of object-mask-asked.c: crates 0, 1, 2, 4 and 8 bytes into a buffer aligned to 64. What is printed doesn't hang on its place.
#include <stdio.h>
#include <string.h>
struct crate { int weight; int count; long paid; };
struct hoist { struct crate *load; int lifts; };
void crate_weighed(struct crate *c, int weight);
int crate_slant(const struct crate *c, int *all);
int dial_turned(int *dial, int to);
unsigned long dial_place(int *dial);
void hoist_loaded(struct hoist *h, struct crate *c, int wet);
long hoist_lifted(struct hoist *h);
int spare_filled(int weight);
long crate_charged(struct crate *c, long fee);
int crate_shoved(struct crate *c);

void crooked(int weight)
{
	printf("  crooked at %d\n", weight);
}

static _Alignas(64) char room[64];

int main(void)
{
	static const int ins[] = { 0, 1, 2, 4, 8 };
	struct hoist h = { 0, 0 };
	int all = 0;

	for (int i = 0; i < 5; i++) {
		char *at = room + ins[i];
		void *p = at;
		struct crate now = { 0, 7, 50 };
		long fee, place;
		int slant, turned, shoved;

		memcpy(at, &now, sizeof(now));
		printf("%d in\n", ins[i]);
		crate_weighed(p, 30 + i);
		slant = crate_slant(p, &all);
		fee = crate_charged(p, 20);
		shoved = crate_shoved(p);
		printf("  slant %d, all %d, fee %ld, shoved %d\n", slant, all, fee, shoved);
		turned = dial_turned(p, 9);
		place = (long)(dial_place(p) - (unsigned long)room);
		printf("  turned %d, place %ld\n", turned, place);
		/* (the lowest bit is free on an even address alone) */
		for (int wet = 0; wet < 2 && ins[i] % 2 == 0; wet++) {
			long lifted;

			hoist_loaded(&h, p, wet);
			lifted = hoist_lifted(&h);
			printf("  %s: lifted %ld, lifts %d\n", wet ? "wet" : "dry", lifted, h.lifts);
		}
		memcpy(&now, at, sizeof(now));
		printf("  weight %d, count %d, paid %ld\n", now.weight, now.count, now.paid);
	}
	printf("spare %d", spare_filled(4));
	printf(" %d\n", spare_filled(5));
	return 0;
}
