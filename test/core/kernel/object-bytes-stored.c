/* The bytes that the running program alone knows (object-bytes-run.c) behind a pointer that a member was given just before it is read there: gcc 15.2 has them where nothing between the two may have
   written the member, no call, no other pointer's store, no store into bytes it shares; stores into other members through the same pointer and tests are no matter. Behind an address that is moved on
   by a number in memory as well, and behind a local that was null first, where a question says that it isn't. Elsewhere nothing is known, and c2r says so where gcc might
   (doc/core/SPEC.md §15.83). Judged with object-bytes-stored.main.c, against gcc's object. Arbace's own, EPL-1.0. */
/* c2r-lost: after_call other_jar through_other overlaid */
/* c2r-mutant: run-given */
/* c2r-mutant: run-given-since */
/* c2r-mutant: run-memory */
/* c2r-mutant: run-null-told */
typedef unsigned long size;
void *fetch(size n) __attribute__((alloc_size(1)));
void *grow(void *old, size n, size each) __attribute__((alloc_size(2, 3)));
void look(void);
struct jar { int id; unsigned count; char *notes; size len; };
struct head { struct head *next; int kind; void *hdr; };
union box { struct { int kind; char *notes; } text; struct { int kind; size word; int more; } number; };
#define LEFT(p) (long)__builtin_dynamic_object_size(p, 0)
static inline __attribute__((__always_inline__)) long asked(const void *p, long n) { return __builtin_dynamic_object_size(p, 0) * 10 + n; }

long given(struct jar *j, size n) { j->notes = fetch(n); if (!j->notes) return -2; return LEFT(j->notes); }
long in_turn(struct jar *j, size n, int k) { j->notes = 0; if (n) { j->notes = fetch(n); if (!j->notes) return -2; if (k) return asked(j->notes + 2, k); } return 0; }
long beside(struct jar *j, size n) { j->notes = fetch(n); j->id = 3; j->len = n; return LEFT(j->notes + j->id); }
long further(struct head **out, size n) { struct head *h = fetch(sizeof *h + n); if (!h) return -2; h->hdr = h + 1; *out = h; return LEFT(((struct head *)fetch(n))->hdr); }
long header(size n) { struct head *h = fetch(sizeof *h + n); if (!h) return -2; h->hdr = (void *)(h + 1); return LEFT(h->hdr); }
long named_twice(char **at, size n) { *at = fetch(n * 4); if (!*at) return -2; return LEFT(*at) * 10000 + LEFT(*at + 1); }
long of_union(union box *b, size n) { b->text.kind = 1; b->text.notes = fetch(n); if (!b->text.notes) return -2; b->text.kind = 2; return LEFT(b->text.notes); }
long overlaid(union box *b, size n) { b->text.notes = fetch(n); b->number.word = 0; return LEFT(b->text.notes); }
long after_call(struct jar *j, size n) { j->notes = fetch(n); look(); return LEFT(j->notes); }
long other_jar(struct jar *j, struct jar *k, size n) { j->notes = fetch(n); k->notes = 0; return LEFT(j->notes); }
long through_other(struct jar *j, char **p, size n) { j->notes = fetch(n); *p = 0; return LEFT(j->notes); }
long two_ways(struct jar *j, size n, int k) { if (k) { j->notes = fetch(n); return LEFT(j->notes); } j->notes = fetch(n + 5); return LEFT(j->notes); }
long at_count(struct jar *j, size n) { char *w = fetch(n); if (!w) return -2; return LEFT(&w[j->count]) * 1000 + asked(w + j->count * 2 + j->id, 1); }
long grown(struct jar *j, size n) { char *w = grow(j->notes, n, 2); if (!w) return -2; j->notes = w; return asked(w + j->count * 2, 3); }
long null_first(struct jar *j, size n, int k)
{
	char *w = 0;
	switch (k) {
	case 1: w = fetch(n + 1); if (!w) return -2; break;
	case 2: if (n > 4) { w = fetch(n); if (!w) return -3; } break;
	default: break;
	}
	if (w) { long room = LEFT(w); j->notes = w; return room; }
	return -4;
}
