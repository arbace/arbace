/* Our own writing: an object of a function that is lent out whole and handed over by words stands at a multiple of 8, whatever its type asks: nothing of the unit is copied by less than that
 * needs. In a unit for a processor that takes no access out of line.
 * nobj-opts-arm64: -mstrict-align
 * nobj-regs: body
 * nobj-mutant-arm64: table-room:found
 */
struct pair { int a, b; }; struct bay { int from, to, kind; };
extern int width(struct pair); extern struct pair grow(struct pair, int); extern void lent(const void *, int);
int first(int k) { int one = k; lent(&one, 4); struct pair p = { k, k + 1 }; lent(&p, 8); return width(p); }
int second(int k) { struct pair p = grow((struct pair){ k, 3 }, 2), q = p; int one = k + 2; lent(&one, 4); q.a += one; return width(q) * 100 + width(grow(q, one)); }
struct pair third(int k) { int n = k; lent(&n, 4); struct pair r = { n, k * 2 }; lent(&r, 8); return r; }
int fourth(struct pair p, struct bay b) { lent(&p, 8); lent(&b, 12); struct bay c = { b.to, b.from, p.a }; lent(&c, 12); return c.kind; }
struct crate { char pads[40]; }; extern int heavy(struct crate);
int sixth(int k) { struct crate c; for (int i = 0; i < 40; i++) c.pads[i] = i ^ k; int one = k; lent(&one, 4); return heavy(c) + one; }
struct pair fifth(struct pair p, int k) { struct pair r = p; int m = r.b + k; lent(&m, 4); r.a += m; return r; }
