/* Our own writing (c-random-1231): a harbour's tables, their entries packed: a bit-field that begins within a byte and has more bits than are left in its eight
 * bytes stands in nine or in ten. An object's beginning lays it down whole, as a store would, and leaves the bits on either side to their own fields.
 * nobj-mutant: last-bytes
 */
typedef unsigned long u64; typedef unsigned char u8;
struct tide { short berth : 10; u64 at : 63; u8 flags : 7; } __attribute__ ((packed));
struct ebb { u8 kind : 7; long depth : 58; } __attribute__ ((packed));
struct tide table[3] = { { -200, 0x7123456789abcdefUL, 0x55 }, { .at = 0x4000000000000001UL }, { 1, 5, 0x7f } };
const struct ebb low[2] = { { 0x7f, -2 }, { 1, 0x1ffffffffffffffL } };
long berth(int i) { return table[i].berth; }
u64 at(int i) { return table[i].at; }
int flags(int i) { return table[i].flags; }
long depth(int i) { return (long) low[i].depth * 3 + low[i].kind; }
void move(int i, u64 v) { table[i].at = v; }
