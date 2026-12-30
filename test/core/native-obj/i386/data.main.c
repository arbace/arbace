#include <stdio.h>
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
struct head { u8 kind; long count; u64 whole; const char *name; u16 last; };
struct links { struct links *next; struct head *h; long (*fn) (long); u8 tail; };
extern struct head head; struct head other = { 1 };
extern const char banner[]; extern long *const ends[3]; extern struct links first, second;
extern u8 flags[], ratio[], minus[], mask[], big[], room[], pad[];
extern long base, at; extern const u16 prices[]; extern void *self;
struct dish { int n; const char *name; int grams[4]; int (*eaten) (int); };
#define EDGES(s) extern char __start_##s[], __stop_##s[]
EDGES (dishes); EDGES (doubles); EDGES (within); EDGES (eights);
static void show (const char *n, const void *p, int k) { printf ("%s", n); for (int i = 0; i < k; i++) printf (" %02x", ((const u8 *) p)[i]); printf ("\n"); }
int main (void)
{
	int n = 0;
	printf ("%d %ld %lx %lx %s %x\n", head.kind, head.count, (unsigned long) (head.whole >> 32), (unsigned long) head.whole, head.name, head.last);
	show ("head", &head, 16); show ("tail", &head.last, 4);
	printf ("%s\n%d %d %ld\n", banner, (int) (ends[1] - ends[0]), (int) (ends[2] - ends[0]), ends[0][3]);
	printf ("%d %d %d %d %d\n", first.next == &second, second.next == &first, first.h == &head, second.h == &other, first.tail);
	show ("flags", flags, 12); show ("ratio", ratio, 8); show ("minus", minus, 8); show ("mask", mask, 16); show ("big", big, 8); show ("pad", pad, 12);
	for (int i = 0; i < 300; i++) n += room[i];
	printf ("%d %lx %lx %x %x %d\n", n, base, at, prices[0], prices[1], self == (void *) &self);
	for (struct dish *c = (struct dish *) __start_dishes; c < (struct dish *) __stop_dishes; c++) n += c->n * 10 + (c->name[0] == 't');
	printf ("%d ", n);
	printf ("%d %d %d %d\n", (int) (__stop_dishes - __start_dishes), (int) (__stop_doubles - __start_doubles), (int) (__stop_within - __start_within), (int) (__stop_eights - __start_eights));
	return 0;
}
