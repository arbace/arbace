/* The bytes of an object of an enum's type (doc/core/SPEC.md §15.56): those of the integer type under it, which the enum's values and its attribute choose; an array of enums that many times.
   c2r had none for them, so a check of a length known only when the program runs was not made.
   Judged with object-bytes-enum.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: os-enum */
#define PART(p) ((long)__builtin_object_size(p, 1))
#define REST(p) ((long)__builtin_object_size(p, 0))
enum season { SPRING, SUMMER, AUTUMN, WINTER };
enum tide { EBB, FLOOD } __attribute__((__packed__));
enum span { SECOND = 1, AEON = 1ul << 40 };
struct log { int day; enum season seen[5]; enum tide low[3]; enum season last; };
void met(void *);
enum season year[4];

void all(long *a, struct log *g, enum season now)
{
	enum season one = now, row[3];
	enum tide two, shore[6];
	enum span long_one;
	__typeof__(now) same = now;
	met(&one); met(row); met(&two); met(shore); met(&long_one); met(&same);
	a[0] = REST(&one); a[1] = REST(row); a[2] = REST(row + 1); a[3] = PART(&two); a[4] = PART(shore + 2); a[5] = REST(&long_one); a[6] = REST(&same); a[7] = REST(year);
	a[8] = PART(g->seen); a[9] = REST(g->seen); a[10] = PART(g->low); a[11] = PART(&g->last); a[12] = PART(&g->seen[3]);
}
/* N bytes into an array of three enums, -1 for more than there is room for */
int fill(int n)
{
	enum season row[3] = { SPRING };
	long room = REST(row);
	if (room != -1 && room < n) return -1;
	__builtin_memset(row, WINTER, n);
	met(row);
	return ((unsigned char *)row)[n - 1];
}
