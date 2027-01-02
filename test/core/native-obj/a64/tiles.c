/* Our own writing: what stands at a multiple of 4 and is copied and cleared whole, a few bytes, many and more than are written in place, over itself too, in a unit whose processor takes no
 * access out of line: by fours, and by eights nowhere but where the frame keeps them.
 * nobj-opts-arm64: -mstrict-align
 * nobj-regs: body
 * nobj-mutant-arm64: strict-wide
 */
struct tile { int x, y, z; }; struct row { struct tile t[5]; }; struct floor { struct row r[4]; int tail; };
extern void lent(const void *, int);
void put(struct tile *to, const struct tile *from) { *to = *from; }
void along(struct row *to, const struct row *from) { *to = *from; }
void over(struct floor *to, const struct floor *from) { *to = *from; }
void wipe(struct tile *t, struct row *r, struct floor *f) { *t = (struct tile){ 0 }; *r = (struct row){ { { 0 } } }; *f = (struct floor){ { { { { 0 } } } } }; }
int shuffle(const struct floor *f, int i) { struct floor own = *f; own.r[i] = own.r[i + 1]; own.r[0].t[i] = f->r[3].t[4]; lent(&own, sizeof own); struct tile last = own.r[i].t[2]; return last.x + last.y * 3 + last.z * 5; }
void moved(struct row *to, const struct row *from, int n) { struct row held = from[n]; held.t[n].x ^= 1; to[n + 1] = held; to[n] = from[2]; }
int both(struct tile *t, int n) { struct tile one = { n, n + 1, n + 2 }, two; two = t[n] = one; return two.x * 100 + two.z; }
