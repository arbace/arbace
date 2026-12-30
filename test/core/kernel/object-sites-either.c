/* An assertion over __builtin_object_size of a pointer that is one of several: null or a local's address, one of two objects, by an `if`, a `?:` or an argument that is either, or of one block that two ways ask for; of a part of what a member points to, `&p->m->n` (doc/core/SPEC.md §15.83).
   Which number gcc has of them hangs on its passes, the largest, the unknown where null is among them, or one way's alone: where all answer the assertion alike it is decided.
   A joiner's yard, the task this file's own: `foot` gives the last byte of a ladder of so many rungs that is leant against a piece of wood, and asks whether the wood is that long; a ladder counted while the program runs stands on the end of a wood that is too short for it. Judged with object-sites-either.main.c, against gcc's object. Arbace's own, EPL-1.0. */
/* c2r-mutant: os-either */
/* c2r-mutant: os-arrow */
/* c2r-mutant: os-back */
/* c2r-mutant: os-called */
/* c2r-mutant-refused: an assertion c2r cannot decide */
typedef unsigned long size;
extern void too_short(void) __attribute__((__error__("the ladder stands on no wood")));
void paint(void *wood, size n);
#define ALWAYS static inline __attribute__((__always_inline__))
ALWAYS unsigned char *foot(void *wood, size rungs)
{
	const size length = __builtin_object_size(wood, 0);
	size over = 0;
	if (rungs > length) { over = rungs - length; if (__builtin_constant_p(rungs)) too_short(); }
	return (unsigned char *)wood + rungs - 1 - over;
}
struct plank { int left; int right; };

long null_or_mine(int k) { long beam = 1, *at = 0; paint(&beam, 8); if (k) at = &beam; if (at) *foot(at, sizeof beam) = 2 + k; return beam; }
long null_or_part(int k) { struct plank p = { 1, 2 }; int *at = 0; paint(&p, 8); if (k > 1) at = &p.right; if (!at) return 11; *foot(at, sizeof p.right) += 4; return p.right - p.left; }
long one_of_two(int k) { long a = 3; int b = 4; paint(&a, 8); paint(&b, 4); void *at = &a; if (k) at = &b; *foot(at, 3) = 9; return a % 0x7fffffff - b; }
long by_arms(int k) { long a = 5; struct plank p = { 6, 7 }; paint(&a, 7); paint(&p, 5); *foot(k ? (void *)&a : (void *)&p, 8) = 64 + k; return a % 1000 + p.left % 1000 + p.right % 1000; }
ALWAYS long lean(char *wood, int k) { char *at = wood; if (k) at = wood + 1; return *foot(at, 3); }
long leant(int k) { char wood[4] = "fir"; paint(wood + 1, k); return lean(wood, k) * 10 + wood[1]; }
long unsaid(int k, size rungs) { long a = 8; void *at = 0; paint(&a, 3); if (k) at = &a; if (rungs > 8) rungs = 8; if (at) *foot(at, rungs) = 5; return a; }
long shorter(int k, size rungs) { unsigned char oak[6], ash[6], *wood = k ? oak : ash; paint(wood, 6); return (foot(wood, rungs) - wood) * 10 + wood[2]; }
/* wood of a constant length, from one of two that saw it, and that by one of two ways, with a shaving swept up or not */
void *sawn(int tree, size n) __attribute__((alloc_size(2)));
void *split(size n) __attribute__((alloc_size(1)));
extern int wet, shavings;
ALWAYS void *timber(int tree, size n) { return wet > tree ? split(n) : sawn(tree * 2, n); }
#define BENCH(tree, n) ({ void *wood; if (shavings) { shavings += 3; wood = timber(tree, n); } else wood = sawn(tree, n); wood; })
long benches(int tree) { unsigned char *b = BENCH(tree, 1500); if (!b) return -tree; *foot(b, 1500) += 6; return b[0] * 1000 + b[1499]; }
long long_bench(void) { unsigned char *b; b = BENCH(1, 7000); *foot(b, 6999) = 77; return b[6998] - b[6999]; }
/* a part of what a member points to: gcc knows nothing of it, whatever length is asked; of the same length nothing is wrong where the function has put something of a known size there */
struct tray { int mark; int pens[3]; }; struct desk { struct tray *tray; int legs; }; struct office { struct desk *desk; };
long pens(struct desk *d) { return *foot(&d->tray->pens, 37) + d->legs; }
long far_pens(struct office *o) { *foot(&o->desk->tray->pens, sizeof(int[3])) = 1; return o->desk->tray->pens[2]; }
long held_pens(struct office *o) { struct desk *d = o->desk; return *foot(&d->tray->pens[1], 5) * 2 - d->tray->mark; }
/* what was read from a member and is put back there, one that shares its place, so that its stores are not all there is to it; a member of a local structure after a call that was given its address: gcc knows nothing of either */
struct wish { union { int *seats; long number; }; long rest; };
int wished(struct wish *w) { int *s = w->seats; w->rest -= 5; *foot(s, 21) = 3; w->seats = s; return s[5] + s[0]; }
/* three pads in a ring, each a place further, and a line drawn on the one that lies in front */
struct pad { int lines; int line[7]; }; struct ring { struct pad *front, *left, *right; };
int turned(struct ring *r, int times) { while (times-- > 0) { struct pad *f = r->front; r->front = r->left; r->left = r->right; r->right = f; r->front->lines++; } *foot(r->front->line, 26) = 1; return r->front->line[6] + r->front->lines; }
/* a clock whose dial somebody winds, or changes for a larger one */
struct clock { int hour; unsigned char *dial; }; struct smith { void (*wind)(struct clock *); };
int wound(struct smith *s) { struct clock c = { 9, sawn(0, 60) }; do s->wind(&c); while (c.hour < 12); return *foot(c.dial, 72) * 100 + c.hour; }
