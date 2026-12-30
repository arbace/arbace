/* The address of an element of an object whose alignment C raises, taken by an index the array may not hold (doc/core/SPEC.md §15.43): in Rust the array is the field `.0` of a wrapper, and rustc has the raw address of a static mut safe but not that of its field (E0133).
   A theatre has stalls and a balcony, both aligned, and standing places, which are not and whose address needs no block. Judged against gcc's object of this file, linked with object-align-address.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: align-bare */
struct seat { short row, place; long price; };
struct balcony { char lamps; struct seat seats[5]; };
static struct seat standing[6], stalls[12] __attribute__((__aligned__(512)));
static struct balcony balcony __attribute__((__aligned__(32)));

/* a local that some arms of a switch give such an address */
struct seat *sold(char part, int n)
{
	struct seat *s = 0;
	switch (part) {
	case 'b': s = &balcony.seats[n / 2]; break;
	case 's': s = &stalls[n]; break;
	case '-': s = &standing[n]; break;
	}
	return s;
}
struct seat *stood(int n) { struct seat *s; s = &standing[n]; return s; }
/* an arm that steps from another pointer, and one that gives up */
struct seat *offered(unsigned n, struct seat *folding)
{
	struct seat *s;
	if (!(n & 1))
		s = &stalls[n >> 1];
	else if (folding)
		s = folding + n - 3;
	else
		return 0;
	return s;
}
/* given back at once: a member of an element, a place behind the last by a constant, an array within the object */
long *price(unsigned n) { return &stalls[n].price; }
struct seat *exit_door(void) { return &stalls[12]; }
struct seat *upstairs(int n) { return &balcony.seats[n]; }
/* an array of the function's own */
int *bell(int k) { static int rung[3] __attribute__((__aligned__(64))) = { 7, 5, 9 }; int *r; r = &rung[k]; return r; }
long crooked(void) { return (long)stalls % 512 + (long)&balcony % 32 + (long)bell(0) % 64; }
