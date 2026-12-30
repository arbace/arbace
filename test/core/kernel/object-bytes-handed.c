/* Sizes that the running program alone knows, handed on (doc/core/SPEC.md §15.83): to an inline function that asks for the bytes behind its parameter, to one that hands it on, to a plain static
   one; a pointer that a function gives back, made there with GNU's alloc_size or null. An always_inline function's own alloc_size is lost where gcc inlines it: its body tells.
   Judged with object-bytes-handed.main.c, against gcc's object. Arbace's own, EPL-1.0. */
/* c2r-mutant: run-came */
/* c2r-mutant: run-params */
/* c2r-mutant: run-static */
/* c2r-mutant: run-late */
/* c2r-mutant: run-back */
#define ALWAYS static inline __attribute__((__always_inline__))
typedef unsigned long size;
void *fetch(size n) __attribute__((alloc_size(1)));
void *any(size n);
void note(void *p, size n);
struct crate { int weight; char label[12]; char goods[]; };
#define LEFT(p) __builtin_dynamic_object_size(p, 0)
#define PART(p) __builtin_dynamic_object_size(p, 1)

ALWAYS long write(char *to, int with, size n)
{
	size room = PART(to), whole = LEFT(to);
	if (room != -1 && room < n) return -(long)room;
	if (whole != -1 && whole < n) return -1000 - (long)whole;
	__builtin_memset(to, with, n);
	return n;
}
ALWAYS long write_on(char *to, size n) { char *p = to; return write(p, 5, n); }
ALWAYS long write_goods(struct crate *c, size n) { return write(c->goods, 7, n); }
static long write_twice(char *to, size n) { long a = write(to, 1, n); note(to, n); return a * 100 + write(to + 1, 2, n); }
ALWAYS void *fetch_more(size n, int kind) { note(0, kind); return ({ void *r; r = fetch(n); r; }); }
ALWAYS void *fetch_said(size n) __attribute__((alloc_size(1)));
ALWAYS void *fetch_said(size n) { return any(n); }
ALWAYS void *fetch_clean(size n) { char *p = fetch(n); if (!p) return 0; __builtin_memset(p, 0, 4); return p; }
ALWAYS void *fetch_checked(size n) { if (n > 2000) return 0; return fetch(n); }

long direct(size n, size want) { char *p = fetch(n); return write(p, 3, want); }
long label(size n, size want) { struct crate *c = fetch(n); return write(c->label, 3, want); }
long goods(size n, size want) { struct crate *c = fetch(sizeof *c + n); return write_goods(c, want); }
long twice(size n, size want) { char *p = fetch(n); n = 0; return write_twice(p, want); }
long unknown(size n, size want) { char *p = any(n); return write(p, 3, want); }
long more(size n, size want) { char *p = fetch_more(n, 8); return write(p, 3, want); }
long said(size n, size want) { char *p = fetch_said(n); return write(p, 3, want); }
long clean(size n, size want) { char *p = fetch_clean(n); if (!p) return 0; return write(p, 3, want); }
long untested(size n, size want) { char *p = fetch_checked(n); note(p, n); return write(p, 3, want); }
long checked(size n, size want) { char *p = fetch_checked(n * 2); if (!p) return 0; return write(p + 1, 3, want); }
/* a part's bytes, a constant, through a function whose other call gives what only the running program knows (there which of the two sizes stops it is not asked: a part's is not said after a step) */
long part_on(size n, size want) { struct crate c; note(&c, n); long r = write_on(c.label, want); note(&c, n); return r; }
long rest_on(size n, size want) { char *p = fetch(n); p += 2; long r = write_on(p, want); return r < 0 ? -1 : r; }
/* a pointer handed on and stepped back there, to what stands before it or up to the block's start (in front of that, by the running program's number, gcc has no byte and c2r the unknown, a row `wide`: not asked here) */
struct hook { int turns; };
struct coat { char owner[10]; struct hook hook; char lining[6]; };
static char rack[20];
static long before(char *to, int by, size n) { to -= by; size left = LEFT(to); if (left < n) return -(long)left; return left; }
ALWAYS long around(char *to, size n) { char *p = to + 3 - 5; return LEFT(p + 1) * 100 + LEFT(p); }
ALWAYS long owner(struct hook *h, size n) { struct coat *c = (struct coat *)((char *)h - __builtin_offsetof(struct coat, hook)); return LEFT(c) * 10000 + LEFT(c->owner) * 100 + (LEFT(c->owner) < n) + LEFT(c->lining); }
ALWAYS char *same(char *p) { return p; }
long back_local(int by, size want) { char lid[16]; note(lid, 1); long r = before(lid + 3, by, want); note(lid, 1); return r; }
long back_block(size n, int by, size want) { char *p = fetch(n); return before(p + 6, by, want); }
ALWAYS long ahead(char *to) { return LEFT(to + 5) * 100 + LEFT(to); }
/* moved on by the caller's number, kept, and stepped back again there: gcc has the three bytes of the second step */
ALWAYS int spare(char *to, size n) { size left = LEFT(to - 3); return left >= n; }
int back_moved(size n, int by) { char *p = fetch(n); p -= by; note(p, 1); return spare(p, 2); }
long back_rack(void) { return ahead(rack - 1); }
long round_rack(void) { return around(rack + 2, 3) * 10000 + around(&rack[9], 3); }
long round_block(size n) { char *p = fetch(n); return around(p + 4, 3); }
long own_coat(size want) { struct coat c; note(&c, 1); long r = owner(&c.hook, want); note(&c, 1); return r; }
long made_coat(size n, size want) { struct coat *c = fetch(n); return owner(&c->hook, want); }
long same_rack(size n, size want) { char *p = fetch(n); return around(same(rack + 5), want) + around(p, want); }
/* two pointers of a function that change places in a loop, one given back */
ALWAYS char *turned(size n, int k) { char *p = fetch(n), *q = p; while (k--) { char *t = p; p = q; q = t; note(p, 1); } return p; }
ALWAYS char *forth(size n, int k) { char *p = fetch(n), *q = fetch(n); while (k--) { p = q; q = p; note(p, 1); } return q; }
long swapped(size n, int k) { char *p = turned(n, k); return LEFT(p) * 100 + LEFT(p + 1); }
long swapped_too(size n, int k) { char *p = forth(n, k); return LEFT(p); }
