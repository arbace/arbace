/* selfinit-1227 (doc/core/SPEC.md §15.90): a declaration's initializer that reads its own object, or hands its address out. gcc makes the object zero
   and stores it scalar by scalar in the members' order, each value when its turn comes; a literal of Rust is whole before it is stored. A pallet
   on a scale: each layer is weighed on those already there (`tally`), or set down by a hand that writes (`stamp`). An assignment of a
   compound literal is made whole first, in both. Arbace's own, EPL-1.0. */
/* c2r-flags: -ftrivial-auto-var-init=zero */
/* c2r-mutant: own-init */
/* c2r-mutant: own-range */
/* c2r-mutant: own-pads */
/* c2r-mutant: own-zero-once */
typedef unsigned long size;
struct pallet { int base, mid, top, seal; };
struct load { long id; struct pallet on; int marks[4]; int sum; int spare; };
struct tag { unsigned kind:3, side:5, lane:9; int seen; int spare; };
struct slip { char mark; long code; };
struct crate { int kind; union { struct slip slip; long words[2]; } u; int filled; };
struct link { struct link *next, *prev; int n, seen, spare; };
struct __attribute__((packed)) strip { char head; int len; long end; };
extern void out(long); extern int tally(const void *, int); extern int stamp(void *, int, int); extern long fill(long *); extern int say(int);
static void put(const struct pallet *p) { out(p->base); out(p->mid); out(p->top); out(p->seal); }

/* a member read by a later one; written later in the list, still by the members' order */
void stack(int n) { struct pallet p = { .base = n, .mid = p.base + 3, .top = p.mid * 2 }; put(&p); }
void upside(int n) { struct pallet p = { .top = p.base + 1, .base = n }; put(&p); }
/* the address in a call that reads, and in one that writes: a member stored later wins, one stored before does not */
void weighed(int n) { struct pallet p = { .base = n, .mid = tally(&p, 4), .top = tally(&p.mid, 1) }; put(&p); }
void stamped(int n) { struct pallet p = { .base = n, .mid = stamp(&p, 0, 50) + stamp(&p, 3, 60), .top = stamp(&p, 2, 70) }; put(&p); }
/* nested, an array in it, and the list in another order: the calls are the members' */
void loaded(int n) {
  struct load l = { .sum = l.marks[2] + say(5), .marks = { l.on.top + 1, [2] = tally(&l, 8) }, .on = { .base = (int)l.id + say(2), .mid = l.on.base + say(3), .top = l.on.mid }, .id = n + say(1) };
  out(l.id); put(&l.on); for (int i = 0; i < 4; i++) out(l.marks[i]); out(l.sum);
}
/* a range's value once, before its first element is stored */
void rows(int n) { int r[6] = { [0] = n, [1 ... 3] = r[1] + r[0] + 1, [5] = r[2] + tally(r, 5) }; for (int i = 0; i < 6; i++) out(r[i]); }
void bits(int n) { struct tag t = { .kind = n, .side = t.kind + 4, .lane = stamp(&t.seen, 0, 9) + t.side, .seen = t.lane }; out(t.kind); out(t.side); out(t.lane); out(t.seen); }
/* a compound literal: the declaration's own is a list; assigned, it is whole first */
void literal(int n) { struct load l = (struct load){ .id = n, .on = (struct pallet){ .base = (int)l.id + 1, .mid = l.on.base + 1 }, .sum = l.on.mid }; out(l.id); put(&l.on); out(l.sum); }
void again(int n) { struct pallet p = { 1, 2, 3, 4 }; p = (struct pallet){ .base = n, .mid = p.base + 10, .top = tally(&p, 4) }; put(&p); }
/* a statement expression, an asm statement, a for's own, a jump back over the declaration */
void inner(int n) { struct pallet p = { .base = n, .mid = ({ int t = p.base; p.seal = 7; t * 2; }), .top = p.seal }; put(&p); }
void round(int n) { for (struct pallet p = { .base = n, .mid = p.base + 2 }; p.base < p.mid; p.base++) put(&p); }
void back(int n) { int i = 0; top: ; struct pallet p = { .base = i + p.seal, .mid = p.base + n }; put(&p); p.seal = 90; if (i++ < 2) goto top; }
/* the object is another function's too */
void lent(int n) { struct pallet p = { .base = n, .mid = p.base + 1, .top = tally(&p, 4) }; int look(void) { return p.mid + p.top; } p.seal = look(); put(&p); }
/* a call fills a union through another member than the one its padding is counted by */
void crated(int n) { struct crate c = { .kind = n, .filled = fill(c.u.words) }; out(c.kind); out(c.u.words[0]); out(c.u.words[1]); out(c.filled); }
void strips(int n) { struct strip s = { .head = n, .len = s.head * 100, .end = s.len + 1L }; out(s.head); out(s.len); out(s.end); }
/* a head that names itself: an address alone, the literal as it was; with a reader beside it, not */
void ring(int n) { struct link h = { .next = &h, .prev = &h, .n = n }; out(h.next == &h); out(h.prev == &h); out(h.n); out(h.seen); }
void ringed(int n) { struct link h = { .next = &h, .prev = h.next, .n = n, .seen = tally(&h.n, 2) }; out(h.next == &h); out(h.prev == &h); out(h.n); out(h.seen); }
/* sizeof and offsetof read nothing */
void sized(int n) { struct pallet p = { .base = sizeof(p), .mid = __builtin_offsetof(struct pallet, top) + n }; put(&p); }
