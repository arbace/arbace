/* Our own writing: a unit for a processor that takes no access out of line (-mstrict-align). Every scalar stands at a multiple of its size and what is copied whole at one of 8.
 * nobj-opts-arm64: -mstrict-align
 * nobj-regs: body
 */
typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef unsigned long u64;
struct parcel { u64 weight; u32 street; u16 door; u8 floor, bell; u64 stamps[3]; };
struct note { u64 text; };
struct van { struct parcel load[2]; struct note slip; };
void move(struct parcel *to, const struct parcel *from) { *to = *from; }
struct note fold(struct note a, u64 b) { struct note r = { a.text ^ b }; return r; }
void park(volatile struct note *at, struct note n) { *at = n; }
u64 count(const struct van *v) { struct van own = *v; u64 s = own.slip.text; for (int i = 0; i < 2; i++) s = s * 31 + own.load[i].weight + own.load[i].street + own.load[i].door + own.load[i].floor + own.load[i].bell + own.load[i].stamps[2]; return s; }
u32 deliver(struct van *v, int i, u16 door) { struct parcel *p = &v->load[i]; p->door = door; p->floor++; p->street += door; v->slip = fold(v->slip, p->street); return p->street; }
int reach(u64 a, long b, u32 *r) { return __builtin_add_overflow(a, b, r); }
