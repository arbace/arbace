/* The rest of an array from an index of the running program's, in a structure that a parameter leads to: gcc 15.2 has the array's own bytes less the way to the element, also where nobody knows how
   large the structure's block is (__builtin_dynamic_object_size of type 1, doc/core/SPEC.md §15.83); of the whole object, type 0, nothing. Judged with object-bytes-index.main.c, against gcc's object.
   Arbace's own, EPL-1.0. */
/* c2r-flags: -fstrict-flex-arrays=3 */
/* c2r-mutant: run-part-alone */
typedef unsigned long size;
typedef unsigned char u8;
void *fetch(size n) __attribute__((alloc_size(1)));
#define LEFT(p) (long)__builtin_dynamic_object_size(p, 0)
#define PART(p) (long)__builtin_dynamic_object_size(p, 1)
struct mix { long state[4]; size count; u8 store[64]; };
struct span { long from, to; short who; };
struct spans { int n; struct span row[8]; char tail[4]; };
static inline __attribute__((__always_inline__)) long asked(const void *to, long n) { return __builtin_dynamic_object_size(to, 1) * 10 + n; }

long from_index(struct mix *m) { const size at = m->count % 64; return PART(&m->store[at]); }
long from_step(struct mix *m, size n) { size at = (m->count + n) % 64; return PART(m->store + at) * 1000 + asked(&m->store[at], 1); }
long start(struct mix *m) { return PART(m->store); }
long whole(struct mix *m) { const size at = m->count % 64; return LEFT(&m->store[at]); }
long rows(struct spans *s, int i) { s->n--; return PART(&s->row[i]) * 1000 + PART(&s->row[i + 1]); }
long past_end(struct spans *s, unsigned i) { return PART(&s->tail[i]); }
long in_block(size n, size at) { struct mix *m = fetch(n); long room; if (!m) return -2; room = PART(&m->store[at]); return room; }
long given_by(size n, size at) { struct mix *m = fetch(n); if (!m) return -2; return asked(&m->store[at], 2); }
