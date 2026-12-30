/* A pointer moved on by a number that nobody knows, `text + skip`: __builtin_object_size, types 0 and 1, has the whole object's bytes there, an allocated block's, a named one's, of an array that is a member the array's own as type 1 alone; none of a
   row, a literal or a member as type 0 (doc/core/SPEC.md §15.56). Before, each was unknown, and a check of a copy that is longer than its whole block was left out, in the function itself without a word. The sizes and the checks as they come are printed by
   object-bytes-anywhere.main.c. Arbace's own, EPL-1.0. */
/* c2r-flags: -O2 -fstrict-flex-arrays=3 */
/* c2r-lost: keep named */
/* c2r-mutant: os-anywhere */
typedef unsigned long size;
#define ALWAYS static inline __attribute__((__always_inline__))
#define ALL(p) (long)__builtin_object_size(p, 0)
#define PART(p) (long)__builtin_object_size(p, 1)
void *fetch(size n) __attribute__((__alloc_size__(1)));
void *fetch_more(size n) __attribute__((__alloc_size__(1)));
void give(void *), use(void *), note(int, long, long), too_long(long, size), put(void *, const void *, size);
int next(void);
struct row { int at; char name[24]; int end; char last[8]; };
struct open { int n; char tail[]; };
struct only { char name[12]; };
static char shelf[4][10], board[40];
char sign[] = "abcdef";
/* (a mill that grinds small sacks at once, where the size is a constant, and sends for the others) */
ALWAYS void *mill(size n) { if (!__builtin_constant_p(n)) return fetch_more(n); if (n < 3000) return fetch(n); return fetch_more(n); }
/* (and a sack that a macro keeps, ground by day or by night, and shown to somebody by night) */
#define SACK(n) ({ void *sack_; if (!next()) { sack_ = mill(n); use(sack_); } else sack_ = mill(n); sack_; })
/* (0: the sack holds them, or nobody knows) */
ALWAYS int wanting(size n, const void *sack) { long all = ALL(sack); if (all < 0 || n <= (size)all) return 0; too_long(all, n); return 1; }
ALWAYS size carry(void *to, const void *from, size n) { if (wanting(n, from)) return n; put(to, from, n); return 0; }
ALWAYS size hand_on(void *to, const void *from, size n) { return carry(to, from, n); }
int print_some(char *to, int n) {
  char *text = SACK(2048); int len = 0;
  if (!text) return -1;
  do { size skip = (size)next(), more = (size)next() * 100u; if (!more) break; if (hand_on(to, text + skip, more)) { len = -2; break; } len += (int)more; } while (--n);
  give(text); return len;
}
void blocks(int i, int j) {
  char *t = fetch(64); int *w; char *u = t + i, *v = t + 8 + i; note(1, ALL(t + i), PART(t + i)); note(2, ALL(u + j), PART(v)); note(3, ALL(t + i + 8), PART(t + 60 - i)); give(t);
  w = fetch(64); note(4, ALL(w + i), PART((char *)w + i)); give(w);
}
void sacks(int i, int j) {
  char *t = SACK(64), *u; if (j) u = fetch(48); else u = fetch_more(48); note(16, ALL(t + i), PART(t + i)); note(17, ALL(u + i), PART(u + 8 + i)); give(t); give(u);
}
void named(int i) {
  char l[32]; struct row r; struct only o; char *p = l, *q = l + 4; use(l); use(&r); use(&o);
  note(5, ALL(l + i), PART(l + 4 + i)); note(6, ALL(p + i), PART(q + i)); note(7, ALL((char *)&r + i), PART(r.name + i)); note(8, ALL(r.name + i), PART(r.last + i));
  note(9, ALL(board + i), PART(sign + i)); note(10, ALL(shelf[1] + i), PART(shelf[1] + i)); note(11, ALL("abc" + i), PART(o.name + i)); note(12, ALL((char *)shelf + i), PART(((char[]){ 1, 2, 3 }) + i));
}
void behind(struct row *p, struct open *f, int i) { note(13, ALL(p->name + i), PART(p->name + i)); note(14, ALL(f->tail + i), PART(f->tail + i)); note(15, ALL((char *)p + i), PART(p->last + i)); }
/* (one that c2r says nothing of, as `q` above: moved on by a constant, kept, and moved on again; gcc says nothing either, and the row stays all the same) */
size keep(char *to, int i, size n) { char *t = fetch(64), *u = t + 4; size r = carry(to, u + i, n); give(t); return r; }
