/* What a chain of calls hands on is asked of each caller once (arbace.kernel.c2r.sites, `several-of-arg`), but not where the way that asks has come by the same read before: there the way is cut short, as it was for the first that asked (doc/core/SPEC.md §15.83).
   `walk` calls itself with a pointer that is null or a block of 8 bytes, by one call at the depths 3 and 1 and by another, or two, at 2: what these two hand on is asked of the outermost by a way that has no read twice, what `room` is handed by one that has.
   `far` hands the same by five calls, none of them twice, so gcc may have the 8 bytes there: the call left out is the object's word, a line of the table. The mutant gives `room` by `walk` what was kept for the two: then the two calls of `room` seem to be one, the first, of which c2r says itself that gcc has no size, and there is no line. Arbace's own. */
/* c2r-flags: -O2 */
/* c2r-gcc-object: a64-several-shared.o */
/* c2r-accepted: room short_of_room left walk - */
/* c2r-mutant: os-several-way */
#define ALWAYS static inline __attribute__((__always_inline__))
void short_of_room(void) __attribute__((__error__("the box is smaller than what is put into it")));
void *box(unsigned long n) __attribute__((alloc_size(1), malloc));
int ask(const char *);
ALWAYS int room(char *p, unsigned long n) { if (__builtin_constant_p(n) && __builtin_object_size(p, 0) < n) short_of_room(); return ask(p); }
static inline int walk(char *p, int n) {
  if (n < 0) return ask(p);
  if (n == 0) return room(p, 16);
  if (n == 2) return walk(p, -1) + walk(p, n - 1);
  return walk(p, n - 1);
}
int ask_of(int k) { char *p = 0; if (k) p = box(8); return walk(p, 3); }
ALWAYS int nearest(char *p) { return walk(p, 0); }
ALWAYS int nearer(char *p) { return nearest(p); }
ALWAYS int near(char *p) { return nearer(p); }
ALWAYS int farther(char *p) { return near(p); }
int far(int k) { char *p = 0; if (k) p = box(8); return farther(p); }
