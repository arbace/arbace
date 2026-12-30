/* The return address (doc/core/SPEC.md §15.36) of a static function that one call names and nobody declares inline: gcc inlines it there from
   -O1 on, so its address is that of the function it stands in, one's too that only a table names. In a section, cold, in a loop, one
   in another, through an inline function, in a function whose address alone is taken; the frame's address likewise. Not so, and gcc's object agrees:
   one of 300 bytes of objects, one called twice that is too large to inline twice, one never inlined, one whose caller is inlined in two places.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-retaddr-once.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: ra-once */
extern void note(void *from);
extern long work(long);
extern void fill(char *);

/* each caller does something after the call: a jump would give the caller's address by luck */
static void *plain(long t) { return work(t) ? __builtin_return_address(0) : 0; }
void *asks(long t) { void *p = plain(t); note(p); return p; }

static __attribute__((__cold__, __section__(".init.text"))) void *cold(long t) { return work(t + 1) ? __builtin_return_address(0) : 0; }
void *colder(long t) { void *p = 0; if (__builtin_expect(t != 0, 0)) p = cold(t); note(p); return p; }

static void *turned(long t) { work(t + 2); return __builtin_return_address(0); }
void *loops(long t) { void *p = 0; for (long i = 0; i < t; i++) p = turned(i); note(p); return p; }

static void *low(long t) { return work(t + 3) ? __builtin_return_address(0) : 0; }
static void *middle(long t) { void *p = low(t); work(4); return p; }
void *deep(long t) { void *p = middle(t); note(p); return p; }

static inline void *between(long t) { return work(t + 5) ? __builtin_return_address(0) : 0; }
static void *over(long t) { void *p = between(t); work(6); return p; }
void *mixed(long t) { void *p = over(t); note(p); return p; }

/* a function that only a table names, by its address: what it calls once, and what is inlined into that, see who called through the table. A porter,
   who looks whether the one who rings stands at the known door, on the known step */
extern void *door, *step;
static int porter(int hour);
int (*const duties[2])(int) = { 0, porter };
static inline __attribute__((__always_inline__)) int stands_there(void) { return (__builtin_frame_address(0) == step) + 2 * (__builtin_return_address(0) == door); }
static int look_out(int hour)
{
	if (work(hour) > 7) return -1;
	return stands_there() + 10 * (int)work(hour + 1);
}
static int porter(int hour)
{
	int seen = hour < 24 ? look_out(hour) : -2;
	work(30);
	return seen;
}

static void **frame(long t) { return work(t + 9) ? __builtin_frame_address(0) : 0; }
void **framed(long t) { void **p = frame(t); note(p); return p; }

/* gcc keeps these apart: their own address, in their caller */
static void *wide(long t) { char b[300]; fill(b); return work(t + b[7]) ? __builtin_return_address(0) : 0; }
void *widely(long t) { void *p = wide(t); note(p); return p; }

#define STEPS t += work(t * 3); t ^= work(t + 11); t += work(t * 5); t ^= work(t + 13); t += work(t * 7); t ^= work(t + 17); t += work(t * 9); t ^= work(t + 19);
static void *twice(long t) { STEPS STEPS STEPS return __builtin_return_address(0); }
void *first(long t) { void *p = twice(t); note(p); return p; }
void *second(long t) { void *p = twice(t + 1); work(20); return p; }

static __attribute__((__noinline__)) void *never(long t) { return work(t) ? __builtin_return_address(0) : 0; }
void *apart(long t) { void *p = never(t); note(p); return p; }

static void *under(long t) { STEPS STEPS STEPS return __builtin_return_address(0); }
static inline __attribute__((__always_inline__)) void *doubled(long t) { void *p = under(t); work(21); return p; }
void *left(long t) { void *p = doubled(t); note(p); return p; }
void *right(long t) { void *p = doubled(t + 2); work(22); return p; }
