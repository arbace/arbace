/* Letters painted on a shop's board that run on over the next member on purpose and stay in the structure, their place handed through a function that gives it back (doc/core/SPEC.md §15.56): they are painted, whether gcc inlines the function or is told not to; a letter past the
   structure is left out where the size is known. How many ran past the member alone is answered. Judged with object-bytes-across.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: os-given */
struct front { char shop[10], street[6]; short number; };
static struct front corner[1];
int left_out;
void seen(void *);

static __attribute__((__noinline__)) char *by_ladder(char *at) { return at; }
static inline char *by_hand(char *at) { return at; }
static __attribute__((__noinline__)) struct front *next_door(struct front *f) { return f; }

/* from the last letter to the first; the answer: how many stand beside the board that AT is on */
static inline __attribute__((__always_inline__)) int painted(char *at, int letters)
{
	unsigned long wall = __builtin_object_size(at, 0), board = __builtin_object_size(at, 1);
	int beside = 0;
	while (letters-- > 0) {
		if (wall != -1ul && wall <= letters) { left_out++; continue; }
		at[letters] = 'a' + letters;
		if (board != -1ul && board <= letters) beside++;
	}
	return beside;
}
int new_front(int n) { struct front f = { "" }; seen(&f); int b = painted(by_hand(f.shop), n); seen(&f); return b * 1000 + f.street[5]; }
int high_front(int n) { struct front f = { "" }; seen(&f); int b = painted(by_ladder(f.shop), n); seen(&f); return b * 1000 + f.street[5]; }
int at_corner(int n) { int b = painted(by_hand(corner[0].shop), n); return b * 1000 + corner[0].street[5]; }
int at_theirs(struct front *f, int n) { int b = painted(by_hand(f->shop), n); return b * 1000 + f->street[5]; }
int at_next(struct front *f, int n) { int b = painted(next_door(f)->shop, n); return b * 1000 + f->street[5]; }
