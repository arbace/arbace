/* Our own writing (knative-1226): aggregates by value, both ways across the call.
 * nobj-mutant: aggr-split
 * nobj-mutant: aggr-pair
 * nobj-mutant: aggr-even
 * nobj-mutant: aggr-hidden
 */
typedef unsigned long ul; typedef unsigned char u8;
struct one { u8 a; }; struct three { u8 a[3]; }; struct bits { int lo : 5; unsigned hi : 20; }; struct eight { int a; short b; u8 c; };
struct twelve { ul a; int b; }; struct sixteen { ul a, b; }; struct big { ul a[3]; u8 z; }; struct none { };
struct even { ul a, b; } __attribute__((aligned(16))); union both { ul w; u8 b[8]; }; struct wide { __int128 v; };
/* defined beside the caller, by another compiler */
struct one their_one(struct one, int); struct three their_three(struct three); struct twelve their_twelve(int, struct twelve); struct sixteen their_sixteen(struct sixteen, struct sixteen);
struct big their_big(struct big, ul); ul their_late(int, int, int, int, int, struct sixteen, int, int, struct even, int); extern struct sixteen (*their_way)(struct eight, struct big);

struct one one(struct one x, int k) { x.a += k; return their_one(x, k + 1); }
struct three three(struct three x) { u8 t = x.a[0]; x.a[0] = x.a[2]; x.a[2] = t; return their_three(x); }
struct bits bits(struct bits x) { x.lo -= 3; x.hi *= 3; return x; }
struct eight eight(short b, struct eight x) { x.b = b; x.a = -x.a; return x; }
struct twelve twelve(struct twelve x, int k) { x.b += k; return their_twelve(k, x); }
struct sixteen sixteen(struct sixteen x, struct sixteen y) { struct sixteen r = { x.a - y.b, x.b - y.a }; return their_sixteen(r, x); }
struct big big(struct big x, ul k) { x.a[2] += k; x.z++; struct big y = their_big(x, k); y.a[0] ^= x.a[1]; return y; }
/* five registers taken: the pair goes whole to the stack, the integer after it to the sixth register */
/* and the aligned one from an even word of the stack on */
ul late(int a, int b, int c, int d, int e, struct sixteen p, int f, int h, struct even q, int g) { return 12 * h + a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * p.a + 7 * p.b + 8 * f + 9 * q.a + 10 * q.b + 11 * g; }
ul call_late(ul k) { struct sixteen p = { k, k + 1 }; struct even q = { k + 2, k + 3 }; return their_late(1, 2, 3, 4, 5, p, 6, 8, q, 7); }
struct sixteen through(struct eight x, struct big y) { return their_way(x, y); }
int empty(struct none n, int k, struct none m) { return k + sizeof n + sizeof m; }
union both both(union both x) { x.b[7] = x.b[0]; return x; }
struct wide wider(int a, struct wide x) { x.v += a; return x; }
/* its parameter is its own: the caller's object stays */
static __attribute__((__noinline__)) ul spoil(struct big x) { x.a[0] = 0; return x.a[1]; }
ul stays(struct big *p) { return spoil(*p) + p->a[0]; }
/* an argument's effect after another's reading */
ul turn(struct twelve *p) { return their_twelve(p->b++, *p).a; }
struct sixteen pick(int k, struct sixteen a, struct sixteen b) { return k ? a : b; }
/* an eightbyte of padding takes no register, a bit-field with no name does, a packed element after the first is not asked for its alignment */
struct tail { unsigned a : 3; } __attribute__((aligned(16))); struct longs { long a; } __attribute__((aligned(16))); struct front { int : 32; int : 32; long b; };
struct pk { char c; short s; } __attribute__((packed)); struct p3 { unsigned short a; u8 b; } __attribute__((packed)); struct arr3 { struct p3 t[4]; };
extern struct tail their_tail(int, struct tail, int); extern struct arr3 their_arr3(struct arr3, struct pk, int);
struct tail tail(int a, struct tail h, int b) { h.a += b; return their_tail(a, h, b); }
long full(int a, int b, int c, int d, int e, struct longs h, int g, struct longs k) { return h.a * 10 + g + a + b + c + d + e + 100 * k.a; }
struct front front(int a, struct front h, int b) { h.b = h.b * a + b; return h; }
struct arr3 arr3(struct arr3 p, struct pk q, int b) { p.t[2].a += q.s + b; return their_arr3(p, q, b); }
