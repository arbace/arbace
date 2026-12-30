/* A declaration's initializer that reads its own object, for aarch64 (doc/core/SPEC.md §15.90): the zeroes, then a store a member, in the members' order; a head
   that names itself keeps its literal. Arbace's own, EPL-1.0. */
/* c2r-flags: -ftrivial-auto-var-init=zero */
/* c2r-mutant: own-init */
/* c2r-text: p.base = n */
/* c2r-text: p.mid = p.base.wrapping_add(3) */
/* c2r-text: l.on.mid = l.on.base.wrapping_add(1) */
/* c2r-text: h = link { next: &raw mut h, prev: &raw mut h, n: n } */
/* c2r-no-text: p = pallet { base: n */
struct pallet { int base, mid, top; };
struct load { long id; struct pallet on; int sum; };
struct link { struct link *next, *prev; int n; };
extern int tally(const void *, int);
int stack(int n) { struct pallet p = { .top = tally(&p, 2), .mid = p.base + 3, .base = n }; return p.base * 10000 + p.mid * 100 + p.top; }
int loaded(int n) { struct load l = { .id = n, .on = { .base = (int)l.id + 1, .mid = l.on.base + 1 }, .sum = l.on.mid }; return l.on.base * 100 + l.on.mid * 10 + l.sum; }
int ring(int n) { struct link h = { .next = &h, .prev = &h, .n = n }; return (h.next == &h) + (h.prev == &h) * 2 + h.n * 10; }
