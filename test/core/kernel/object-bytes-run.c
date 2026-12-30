/* The bytes that the running program alone knows (doc/core/SPEC.md §15.83): of a block whose size was the argument of a call, GNU's alloc_size, asked for by __builtin_dynamic_object_size.
   gcc takes the argument as it was at the call, one or the product of two in 64 bits, and takes off every step made since, those of a loop too; a member
   has no more than its own bytes. Each function asks and answers -1 where nothing is known. Judged with object-bytes-run.main.c, against gcc's object. Arbace's own, EPL-1.0. */
/* c2r-mutant: run-alloc */
/* c2r-mutant: run-late */
/* c2r-mutant: run-offset */
/* c2r-mutant: run-null */
/* c2r-mutant: run-part */
/* c2r-mutant: run-reach */
typedef unsigned long size;
void *fetch(size n) __attribute__((alloc_size(1)));
void *fetch_rows(size n, size each) __attribute__((alloc_size(1, 2)));
void *fetch_int(int kind, int n) __attribute__((alloc_size(2)));
void *grow(void *old, size n) __attribute__((alloc_size(2)));
void *any(size n);
void note(void *p, size n);
struct crate { int weight; char label[12]; short seal[4]; char goods[]; };
#define LEFT(p) (long)__builtin_dynamic_object_size(p, 0)
#define PART(p) (long)__builtin_dynamic_object_size(p, 1)
#define STATIC(p) (long)__builtin_object_size(p, 0)

long plain(size n) { char *p = fetch(n); return LEFT(p); }
long fixed(void) { char *p = fetch(40); return LEFT(p) * 1000 + STATIC(p + 8); }
long unsaid(size n) { char *p = any(n); return LEFT(p); }
long still_static(size n) { char *p = fetch(n); return STATIC(p); }
long changed(size n) { char *p = fetch(n); n += 100; note(p, n); return LEFT(p); }
long counted_up(size n) { char *p = fetch(n++); note(p, n); return LEFT(p); }
long rows(size n, size each) { char *p = fetch_rows(n, each); return LEFT(p); }
long rows_of(size n) { char *p = fetch_rows(n, 24); return LEFT(p + 1); }
long from_int(int n) { char *p = fetch_int(3, n); return LEFT(p); }
long larger(void *old, size n) { char *p = grow(old, n); return LEFT(p); }
long stepped(size n) { char *p = fetch(n); return LEFT(p + 8); }
long stepped_by(size n, long i) { int *p = fetch(n); return LEFT(p + i) + 1000 * LEFT(&p[i + 1]); }
long there_and_back(size n, int i) { int *p = fetch(n); return LEFT((p - i) + i); }
long goods(size n) { struct crate *c = fetch(sizeof *c + n); return LEFT(c->goods) * 1000 + PART(c->goods); }
long label(size n, size i) { struct crate *c = fetch(n); return LEFT(c->label) * 1000000 + PART(c->label) * 1000 + PART(c->label + i); }
long seal(size n) { struct crate *c = fetch(n); return LEFT(&c->seal[1]) * 1000 + PART(&c->seal[1]); }
long third(size n, size i) { struct crate *c = fetch(n); return LEFT(c[i].label) * 1000 + PART(c[i].label); }
long kept_label(size n, size i) { struct crate *c = fetch(n); char *l = c->label; return LEFT(l + i) * 1000 + PART(l + i); }
long walked(size n, int k) { char *p = fetch(n); while (k--) p++; return LEFT(p); }
long not_null(size n) { struct crate *c = fetch(n); if (!c) return -5; c->weight = 3; return LEFT(c->goods); }
long out_of_two(size n) { char *p; if (n > 5) p = fetch(n); else { p = fetch(n + 2); p++; } return LEFT(p); }
long null_first(size n) { char *p = 0; if (n == 3) goto out; p = fetch(n); if (!p) goto out; return LEFT(p); out: note(p, n); return -7; }
long one_unknown(size n) { char *p; if (n > 5) p = fetch(n); else p = any(n); return LEFT(p); }
long null_else(size n) { char *p = 0; if (n > 5) p = fetch(n); return LEFT(p); }
long swapped(size n) { char *p = fetch(n), *q = fetch(n + 9), *t; long all = 0; for (int i = 0; i < 2; i++) { all = all * 1000 + LEFT(p); t = p; p = q; q = t; } return all; }
long again_and_again(size n) { char *p = 0; long all = 0; for (int i = 0; i < 3; i++) { p = fetch(n + i); all = all * 100 + LEFT(p + 1); } return all; }
long taken(size n) { char *p = fetch(n); note(&p, n); return LEFT(p); }
long as_a_macro(size n) { char *p; p = ({ void *r; if (n > 9) { note(0, n); r = fetch(n); } else r = fetch(n); r; }); if (!p) return -1; return LEFT(p); }
long guarded(size n, size want) { char *p = fetch(n); if (LEFT(p) != -1 && LEFT(p) < want) return -LEFT(p); __builtin_memset(p, 1, want); return want; }
long from_inside(size n, int k) { char box[24]; note(box, n); char *p = ({ char *t = fetch(n); t + 2; }), *q = ({ char *t = box; t + k; }); return LEFT(p) * 1000 + LEFT(q); }
long back(size n, int i) { char box[24], *p = box + 8, *l; struct crate c; note(box, n); note(&c, n); l = c.label; l += 2; return LEFT(p - i) * 1000 + LEFT(l - i); }
long part_of(int i) { struct crate c; note(&c, i); char *l = c.label; return PART(l + i); }
long part_through(int i, size want) { struct crate c, *k = &c; note(&c, i); char *o = k->label; if (PART(o + i) != -1 && PART(o + i) < want) return -1; return want; }
long over_parts(size n, int i, size want) { struct crate *c = fetch(n); char *l = c->label; l += 2; note(l, n); if (PART(l - i) != -1 && PART(l - i) < want) return -1; return want; }
char tray[2][20];
long in_tray(size i) { char box[24]; note(box, i); return LEFT(box + i) * 1000 + LEFT(&tray[1][i]); }
