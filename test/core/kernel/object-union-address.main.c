/* The harness of object-union-address.c. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct packet {
	struct packet *behind;
	union {
		unsigned long word[7];
		struct {
			union { unsigned long part[4]; char text[32]; };
			long sum;
		} letter;
		struct {
			unsigned short stamp;
			union { unsigned long part[5]; void *held; };
		} parcel;
	};
};
unsigned long *parts_of(struct packet *, int), apart(struct packet *), both(struct packet *), local(unsigned long);
unsigned short *stamp_of(struct packet *);
int has(struct packet *, int);
int main(void)
{
	struct packet p = { 0, { { 0x10007, 21, 32, 43, 54, 65, 76 } } };
	for (int kind = 0; kind < 3; kind++)
		printf("kind %d: %d", kind, has(&p, kind)), has(&p, kind) ? printf(", word %d is %lu\n", (int)(parts_of(&p, kind) - p.word), *parts_of(&p, kind)) : puts("");
	printf("stamp %d, at the first word %d\n", *stamp_of(&p), (void *)stamp_of(&p) == (void *)p.word);
	printf("%lu %lu %lu\n", apart(&p), both(&p), local(0x0900000000000004ul));
	return 0;
}
