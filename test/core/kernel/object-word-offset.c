/* an address held as a number and moved by a constant in a static's initializer (doc/core/SPEC.md §15.39): added on either side, taken
   away, through a cast to another integer, a part's and a function's; and back to a pointer. Judged against gcc's object of
   this file, linked with object-word-offset.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: word-move */
/* c2r-mutant: word-still */
struct pair { int a, b; long c; };
static struct pair pool[4];
extern int outside(void);

unsigned long after = (unsigned long)&pool[1] + 8;
static unsigned long before = 16 + (unsigned long)pool - 4;
long part = (long)(unsigned long)&pool[2].b - 1;
static const unsigned long code = (unsigned long)outside + 1;
static unsigned long whole = (unsigned long)outside;
void *back = (void *)((unsigned long)pool + sizeof(pool));
static int *flagged = (int *)((unsigned long)&pool[3].a) + 1;

long at(int i)
{
	unsigned long p = (unsigned long)pool;
	switch (i) {
	case 0: return after - p;
	case 1: return before - p;
	case 2: return part - p;
	case 3: return code - (unsigned long)outside;
	case 4: return whole - (unsigned long)outside;
	case 5: return (unsigned long)back - p;
	default: return (unsigned long)flagged - p;
	}
}
void move(void) { before++; }
