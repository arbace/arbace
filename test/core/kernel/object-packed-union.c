/* A union laid by GNU's `packed` under its members' alignment (doc/core/SPEC.md §15.3): Rust's `#[repr(C, packed(A))] union`. Alone, in a
   structure at an odd offset, an array of it, with a structure in it, lowered to 2 and to 4; its members read, written,
   counted on, their addresses taken and passed, the whole copied, a volatile member. The harness puts each at every address of 8.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: packed-union */
/* c2r-text: #[repr(C, packed(1))] */
/* c2r-text: #[repr(C, packed(2))] */
/* c2r-text: #[repr(C, packed(4))] */
#define TIGHT __attribute__((packed))
typedef unsigned long long wide;
union coin { short face; unsigned char side[2]; } TIGHT;
union purse { wide sum; int part[2]; union coin small; struct { char kind; short weight; } note; } TIGHT;
struct pocket { char seam; union purse left; union { unsigned hash; unsigned char dust[7]; } TIGHT; union coin row[3]; short end; };
union even { double d; wide bits; short head; } __attribute__((packed, aligned(2)));
union four { wide w; unsigned low; int i; } __attribute__((packed, aligned(4)));
struct shelf { short tag; union even e; char gap; union four f; };

int sizes(void) { return sizeof(union coin) * 10000 + sizeof(union purse) * 1000 + sizeof(struct pocket) * 10 + _Alignof(union purse); }
int offsets(void) { return __builtin_offsetof(struct shelf, e) * 1000 + __builtin_offsetof(struct shelf, f) * 10 + _Alignof(struct shelf); }

wide sum(union purse *p) { return p->sum + p->part[1] + p->small.side[1] + p->note.weight; }
void set(union purse *p, wide v) { p->sum = v; p->part[0] += 3; p->small.face--; p->note.weight ^= 5; }
int step(struct pocket *p, int i) { return p->row[i].face++ + ++p->left.part[i & 1] + (p->hash += i); }
/* a value with an effect of its own: the member's address is held before it */
static int turns;
static int turn(void) { return ++turns * 1000; }
int late(struct pocket *p) { p->left.sum = turn(); p->hash = turn(); p->end = p->row[turns & 1].face = turn(); return turns; }

/* the whole one: copied, given in a list, held in a local, swapped */
void copy(struct pocket *to, const struct pocket *from) { to->left = from->left; to->row[2] = from->row[0]; }
wide local(int v) { union purse u = { .part = { v, 1 } }, w = u; union coin c = { v }; w.small = c; return w.sum ^ u.note.weight; }
void swap(union purse *a, union purse *b) { union purse t = *a; *a = *b; *b = t; }
static struct pocket own = { 1, { .part = { 7, 8 } }, { .hash = 0x01020304 }, { { 5 }, { .side = { 6, 1 } } }, 9 };
struct pocket *mine(void) { own.seam++; return &own; }

/* an address: of the union, of a member's bytes, of a member as a number */
static int bytes(const unsigned char *p, int n) { int s = 0; while (n--) s = s * 3 + *p++; return s; }
int walk(struct pocket *p) { return bytes(p->dust, 7) + bytes((unsigned char *)&p->left.part[1], 4) + bytes(p->row[1].side, 2); }
long where(struct pocket *p) { return ((char *)&p->left.part[1] - (char *)p) * 100 + ((char *)&p->row[2] - (char *)p); }

/* volatile, and lowered to 2 and 4 */
int seen(volatile struct pocket *p) { int v = p->left.part[0]; p->hash = v + 1; return v + p->row[0].face; }
double half(struct shelf *s, double d) { s->e.d += d; s->tag = s->e.head; return s->e.d; }
wide mixed(struct shelf *s, wide v) { s->f.w = v; s->f.low += 9; s->f.i -= 32; return s->f.w * 100 + s->f.low; }
