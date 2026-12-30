/* Our own writing (kadv2-1227): the operands of a call are built from the left and run from the right on x86-64: what a statement in the left one used of the frame
 * (--small-frames) is not the place of a literal, or of a structure by value, in the right one. (On AArch64 they run from the left.)
 * nobj-with: --small-frames
 * nobj-opts: -ftrivial-auto-var-init=zero
 * nobj-mutant: share-operands
 */
struct crate { long eggs[6]; };
long weigh(long hand, const struct crate *c), carry(long hand, struct crate c);
void pack(struct crate *c, long first);
struct crate fetch(long first);
#define THROUGH(x) ({ long _i = (x), _x; __asm__ volatile("" : "=r"(_x) : "0"(_i)); _x; })
#define PACKED(x) ({ long _w = 0; { struct crate _c; pack(&_c, x); _w += THROUGH(_c.eggs[2]); } _w; })
/* an operand with an asm statement, or a block, on the left of a literal or a structure by value */
long left(long n) { return weigh(THROUGH(n), &(struct crate){ { n, 2, 3, 4, 5, 6 } }) + carry(THROUGH(n + 1), fetch(n)); }
long block(long n) { return weigh(PACKED(n), &(struct crate){ { n, 7, 8 } }) * 3 + carry(PACKED(n + 2) + THROUGH(n), fetch(n + 3)); }
long inner(long n) { return weigh(THROUGH(n), &(struct crate){ { PACKED(n), weigh(PACKED(1), &(struct crate){ { n } }), THROUGH(9) } }); }
