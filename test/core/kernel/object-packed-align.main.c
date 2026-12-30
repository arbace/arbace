#include <stdio.h>
struct __attribute__((packed)) entry {
	unsigned short port;
	union {
		unsigned int both;
		struct { unsigned int id : 16, flags : 16; } parts;
	};
	unsigned long due;
	char kind;
};
struct wide { unsigned long low : 40; unsigned long high : 24; };
struct holder { struct wide w[2]; };
struct __attribute__((packed)) deep { char tag; struct holder h; };
struct plain { unsigned int a : 3; unsigned int b : 29; };
extern struct entry table[2];
extern struct deep one;
extern struct plain p;
int sizes(int);
unsigned int id_of(const struct entry *);
void set(struct entry *, unsigned int, unsigned int);
unsigned long sum(const struct deep *);
struct deep made(unsigned long);
unsigned int plain_of(struct plain);

int main(void)
{
	int i;
	for (i = 0; i < 5; i++) printf("size %d: %d\n", i, sizes(i));
	for (int again = 0; again < 2; again++) {
		for (i = 0; i < 2; i++)
			printf("%c: port %d, both %x, id_of %u, due %lu\n", table[i].kind, table[i].port, table[i].both, id_of(&table[i]), table[i].due);
		set(&table[1], 500, 1001);
	}
	{ struct deep d = made(50); printf("deep: %c %lu %lu\n", d.tag, sum(&one), sum(&d)); }
	printf("plain: %u\n", plain_of(p));
	return 0;
}
