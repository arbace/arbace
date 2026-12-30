/* kabi-1226 (doc/core/SPEC.md §15.47): a union GNU's `packed` leaves under its members' alignment, alone, in a structure at an odd place, in an array,
   with a structure among its members, and one aligned to less than its widest member: a `#[repr(C, packed(N))] union`. Before, its unit was refused.
   Its members are read, written and bound where no `*mut T` of theirs may point. Arbace's own, EPL-1.0. */
/* c2r-mutant: packed-union */
typedef unsigned __int128 u128;
union __attribute__((packed)) tag { unsigned short index; unsigned short group; };
union __attribute__((packed)) wide { u128 all; struct { long lo, hi; } half; unsigned char b[16]; };
union __attribute__((packed, aligned(4))) some { long l; int i[2]; };
struct slot { unsigned char op; union { unsigned short n; struct { unsigned char lo, up; } two; } __attribute__((packed)); union tag t; unsigned char end; };
struct row { char c; union wide w; union tag t[3]; union some s; };
_Static_assert(sizeof(struct slot) == 6 && sizeof(struct row) == 32 && _Alignof(union some) == 4, "");
int turns;
static int turn(void) { return ++turns; }
unsigned sizes(int i) { return i == 0 ? sizeof(union tag) * 100 + _Alignof(union tag) : i == 1 ? sizeof(union wide) * 100 + _Alignof(union wide) : i == 2 ? __builtin_offsetof(struct row, s) : sizeof(struct slot); }
int slot_sum(struct slot *p, int n) { int r = 0; for (; n > 0; n--, p++) r += p->n + p->two.up + p->t.group; return r; }
void slot_set(struct slot *p, int n) { for (; n > 0; n--, p++) { p->n = n * 259; p->t.index = turn(); p->end ^= p->two.lo; } }
struct row *row_clear(struct row *p, int n) { for (; n > 0; n--, p++) p->w.all = ({ u128 z = 0; turns++; z; }); return p; }
void row_set(struct row *p, int n) { for (; n > 0; n--, p++) { p->w.half.lo = n; p->w.half.hi += turn(); p->t[turn() % 3].index += 7; p->s.i[1] = n; } }
long row_sum(struct row *p, int n) { long r = 0; for (; n > 0; n--, p++) r += (long)p->w.all + (long)(p->w.all >> 64) + p->t[n % 3].group + p->s.l; return r; }
union tag tag_of(struct slot *p) { return p->t; }
void tag_put(struct slot *p, union tag t) { p->t = t; }
unsigned short tag_seen(volatile union tag *t) { t->index |= 1; return t->group; }
union wide wide_of(int i) { return (union wide){ .half = { i, -i } }; }
void wide_put(struct row *p, union wide w) { p->w = w; }
struct slot begun = { 1, { .n = 0x203 }, { .group = 0x405 }, 6 };
