// The harness of object-through-number.c: a pointer that was reckoned as a number is asked of alone, never read.
#include <stdio.h>
struct box { int lid; char gems[12]; char pins[20]; };
void beads_strung(unsigned long n, unsigned int from);
void pearls_strung(unsigned long n);
void shop_box_opened(void);
void box_opened(struct box *b);
void metal_chosen(unsigned long n, int gold);
void order_taken(unsigned long n, int due);
void beads_moved(unsigned long n);
void beads_noted(unsigned long n);

static _Alignas(16) char drawer[256];
void *beads(unsigned long bytes) { return bytes <= sizeof(drawer) ? drawer : 0; }
void told(const char *what, long all, long part) { printf("%s: %ld %ld\n", what, all, part); }
void covers(const char *what, unsigned long all, unsigned long part, unsigned long there)
{
	printf("%s: %s\n", what, all >= there && part >= there ? "covered" : "too few");
}

int main(void)
{
	static struct box box;

	beads_strung(40, 0);
	beads_strung(40, 13);
	beads_strung(300, 0);
	pearls_strung(11);
	shop_box_opened();
	box_opened(&box);
	metal_chosen(20, 1);
	metal_chosen(20, 0);
	order_taken(6, 3);
	beads_moved(10);
	beads_noted(10);
	return 0;
}
