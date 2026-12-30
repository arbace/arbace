/* The bytes behind an address that a function gives back (doc/core/SPEC.md §15.56): those behind the address it was given, whether gcc inlines the function, and so knows them, or not; of two
   that it may give, the more. c2r had none, so a check of a length known only when the program runs was not made.
   Judged with object-bytes-given.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: os-given */
#define ALWAYS static inline __attribute__((__always_inline__))
struct parcel { int weight; char label[12]; char owner[6]; int stamp; };
void met(void *);

static inline char *plain(char *p) { return p; }
static const char *or_blank(const char *p) { return p ? p : "(blank)"; }
static inline const char *or_long(const char *p) { if (!p) return "a text longer than a label"; return p; }
static inline char *after(char *p) { return p + 3; }
static inline struct parcel *same(struct parcel *p) { return p; }
static inline char *label_of(struct parcel *p) { return p->label; }
ALWAYS const char *always(const char *p) { return p; }
ALWAYS long rest(const char *p) { return __builtin_object_size(p, 0); }
ALWAYS long part(const char *p) { return __builtin_object_size(p, 1); }

void all(long *a, struct parcel *u)
{
	char word[16];
	struct parcel own;
	met(word); met(&own);
	a[0] = rest(plain(word)); a[1] = part(always(own.label)); a[2] = rest(plain(own.label)); a[3] = part(plain(u->label)); a[4] = rest(plain(u->label));
	a[5] = part(or_blank(u->label)); a[6] = part(or_blank(own.owner)); a[7] = part(after(word)); a[8] = part(label_of(u)); a[9] = part(same(u)->owner); a[10] = rest(same(&own)->owner);
	a[11] = rest(plain(always(plain(word)))); a[12] = rest(or_long(word));
}
/* N letters into five, -1 for more than there is room for */
ALWAYS int write(char *to, int n)
{
	long room = __builtin_object_size(to, 1);
	if (room != -1 && room < n) return -1;
	__builtin_memset(to, 'g', n);
	return n;
}
int spell(int n) { char word[5]; met(word); n = write(plain(word), n); met(word); return n; }
int address(struct parcel *u, int n) { return write(plain(u->label), n); }
