/* Two members of one object, each stored from the other, and a size asked behind the first (doc/core/SPEC.md §15.55): the stores of a member are asked once on a way, not without end, and
   what comes round again may be known to gcc. In `turned` it is, the last store being an array's, and gcc 15.2 keeps the call at -O1 and -O2; c2r refuses it by name.
   In `slid` one of the two pointers stored may be read from memory, so gcc knows nothing of either, though one was first asked while the other stood open: dropped, as gcc does.
   The mutant takes what is lost for the unknown and drops the call. Before, c2r's own stack ran over. Arbace's own, EPL-1.0. */
/* c2r-refused: turned: an assertion c2r cannot decide: the call of beyond under a condition that asks __builtin_constant_p, where gcc inlines tight */
/* c2r-printed: tight loose spare spun slid */
/* c2r-gcc-refuses: call to 'beyond' declared with attribute error: beyond the end */
/* c2r-mutant: os-lost */
typedef unsigned long size;
void beyond(void) __attribute__((__error__("beyond the end")));
void fill(void *);
struct wheel { char *near, *far; int teeth; };
static inline __attribute__((__always_inline__)) void tight(const char *p, size n) { if (__builtin_constant_p(n) && n > __builtin_object_size(p, 0)) beyond(); }
static inline __attribute__((__always_inline__)) void loose(const char *p, size n) { if (__builtin_constant_p(n) && n > 64 && n > __builtin_object_size(p, 0)) beyond(); }
static inline __attribute__((__always_inline__)) void spare(const char *p, size n) { if (__builtin_constant_p(n) && n > __builtin_object_size(p, 0)) beyond(); }
int turned(struct wheel *w) { char rim[12]; fill(rim); w->near = w->far; w->far = w->near; w->near = rim; tight(w->near, 20); return rim[w->teeth]; }
int spun(struct wheel *w) { w->far = w->near; w->near = w->far; loose(w->far, 40); return *w->near; }
int slid(struct wheel *w, int k)
{
	char rim[12], *here = rim, *there = rim;
	fill(rim);
	while (k-- > 0) {
		there = here;
		here = k & 1 ? there : w->far;
	}
	if (w->teeth)
		w->near = here;
	else
		w->near = there;
	spare(w->near, 40);
	return *w->near;
}
