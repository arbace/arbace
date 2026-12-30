/* An assertion over the bytes of a member behind an address that a function gives back (doc/core/SPEC.md §15.55, §15.56). Whether gcc inlines that function nobody says before it does, so what
   it would then know of the object decides nothing here; the member is as long as it is declared either way, and gcc refuses the unit when more letters than that are put into it.
   c2r refuses each caller by name. Arbace's own, EPL-1.0. */
/* c2r-refused: spill_own: an assertion that fails for every answer of __builtin_constant_p: the call of too_long_own */
/* c2r-refused: spill_known: an assertion that fails for every answer of __builtin_constant_p: the call of too_long_known */
/* c2r-refused: stencil: an assertion c2r cannot decide: its condition depends on __builtin_constant_p's answer */
/* c2r-refused: spill_handed: an assertion that fails where gcc inlines stencil: the call of too_long_handed */
/* c2r-refused: spill_part: an assertion that fails for every answer of __builtin_constant_p: the call of too_long_part */
/* c2r-refused: spill_chosen: an assertion that fails for every answer of __builtin_constant_p: the call of too_long_chosen */
/* c2r-printed: same second chosen fits_own */
/* c2r-no-undef: too_long_own too_long_known too_long_handed too_long_part too_long_chosen */
/* c2r-mutant: os-sure */
/* c2r-gcc-refuses: declared with attribute error: more letters than the crate's mark has */
typedef __SIZE_TYPE__ size;
struct crate { int mass; char mark[16]; char port[6]; int seal; };
#define REFUSED __attribute__((__error__("more letters than the crate's mark has")))
#define ALWAYS static inline __attribute__((__always_inline__))
void too_long_own(void) REFUSED;
void too_long_known(void) REFUSED;
void too_long_handed(void) REFUSED;
void too_long_part(void) REFUSED;
void too_long_chosen(void) REFUSED;
void seen(void *);
static inline struct crate *same(struct crate *c) { return c; }
static struct crate *second(struct crate *c) { return c + 1; }
static inline struct crate *chosen(struct crate *c, struct crate *d, int n) { if (n) return c; return d; }
/* a constant count N of letters against the ROOM there is */
#define PAINT(to, room, n, fail) do { if (__builtin_constant_p(n) && (n) > (room)) fail(); __builtin_memset((to), 'x', (n)); } while (0)
ALWAYS void stencil(char *to, size n) { size room = __builtin_object_size(to, 1); if (__builtin_constant_p(n) && room != (size)-1 && n > room) too_long_handed(); __builtin_memset(to, 'y', n); }

int fits_own(void) { struct crate k; struct crate *p = same(&k); seen(&k); PAINT(p->mark, __builtin_object_size(p->mark, 1), 16, too_long_own); seen(&k); return k.mass; }
int spill_own(void) { struct crate k; struct crate *p = same(&k); seen(&k); PAINT(p->mark, __builtin_object_size(p->mark, 1), 20, too_long_own); seen(&k); return k.mass; }
int spill_known(void)
{
	struct crate k, *p = same(&k);
	size room = __builtin_object_size(p->mark, 1);
	seen(&k);
	if (__builtin_constant_p(20) && room != (size)-1 && 20 > room) too_long_known();
	__builtin_memset(p->mark, 'z', 16);
	seen(&k);
	return k.seal;
}
int spill_handed(void) { struct crate k; struct crate *p = same(&k); seen(&k); stencil(p->mark, 20); seen(&k); return k.mass; }
int spill_part(void) { struct crate k[2]; struct crate *p = second(k); seen(k); PAINT(p->port, __builtin_object_size(p->port, 1), 7, too_long_part); seen(k); return k[1].seal; }
int spill_chosen(int n) { struct crate k, l; struct crate *p = chosen(&k, &l, n); seen(&k); seen(&l); PAINT(p->mark, __builtin_object_size(p->mark, 1), 17, too_long_chosen); seen(&k); return k.mass; }
