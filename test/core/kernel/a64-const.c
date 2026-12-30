/* What is a constant only where gcc inlines, for aarch64 (doc/core/SPEC.md §15.34, §15.55, §15.70). Bit-fields of a word: their place and width stand in an instruction and,
   as numbers, in a section, and a mask made of the width asks first whether the build knows it. Cups on a shelf: a load whose address is an object's and an index's,
   both parameters, through a local. The harness reads the results and what the sections hold; what must be no constant is a64-const-refused.c. Arbace's own, EPL-1.0. */
/* c2r-text: fn c2r_key_cup__own_shelf<const C2R_AT: i32> */
/* c2r-text: fn c2r_key_cup__shelves__64<const C2R_AT: i32> */
/* c2r-text: :lo12:{o1}+64+8+{o1_at}*4 */
/* c2r-text: fn field<const C2R_FROM: u32, const C2R_WIDTH: u32> */
/* c2r-text: fn c2r_key_middle__12(v: u64 */
/* c2r-mutant: asm-written */
/* c2r-mutant: asm-local-addr */
/* c2r-mutant: asm-sym-offset */
/* c2r-mutant: imm-generic-cast */
/* c2r-mutant: imm-generic-value */
#define inline_ static inline __attribute__((__always_inline__))
typedef unsigned long u64;

/* a number asked, then an instruction's: the width of a field, an even one */
extern void odd_width(void) __attribute__((__error__("a field of whole pairs of bits, their number known")));
inline_ u64 mask(const unsigned int width)
{
  const unsigned int pairs = width / 2;
  if (!__builtin_constant_p(pairs) || pairs * 2 != width) odd_width();
  return (4ul << (width - 2)) - 1;
}
inline_ u64 field(u64 v, const unsigned int from, const unsigned int width)
{
  u64 r;
  asm(".pushsection cut_fields, \"aw\"\n\t.byte %c[from], %c[width]\n\t.popsection\n\tubfx %[r], %[v], #%c[from], #%c[width]" : [r] "=r" (r) : [width] "i" (width), [from] "i" (from), [v] "r" (v));
  return r == (v >> from & mask(width)) ? r : ~0ul;
}
/* the width given on in another type, and another number beside it */
inline_ u64 middle(u64 v, int width) { return field(v, 26, width) + field(v, 0, 2); }
/* one way for a width the build knows, one for another's */
inline_ u64 low(u64 v, const unsigned int width)
{
  if (__builtin_constant_p(width) && mask(width) == 0xffff) return (unsigned short)v;
  return width < 64 ? v & ((1ul << width) - 1) : v;
}
u64 fields(u64 v) { return field(v, 4, 8) * 1000 + field(v, 60, 4); }
u64 middles(u64 v) { return middle(v, 12) * 1000 + middle(v, 6); }
u64 lows(u64 v, int n) { return low(v, 16) * 1000 + low(v, 10) + low(v, n); }

/* an address of two parameters */
struct shelf { char label[8]; int cups[14]; };
static struct shelf own_shelf = { "own", { 1, 2, 3, 4, 5 } };
struct shelf shelves[2] = { { "left", { 10, 20, 30 } }, { "right", { 40, 50, 60 } } };
inline_ int cup(struct shelf *const s, const int at)
{
  int *const place = s->cups + at;
  int r;
  asm("adrp %x0, %c1\n\tldr %w0, [%x0, #:lo12:%c1]" : "=&r" (r) : "S" (place) : "memory");
  return r;
}
inline_ int second(struct shelf *s) { return cup(s, 1); }
/* beside a value and a label: a list of the cups that are asked for */
inline_ int over(struct shelf *const s, const int at, int least)
{
  int *const place = &s->cups[at];
  asm goto("cmp %w1, %w0\n\tb.gt %l[more]\n\t.pushsection asked, \"aw\"\n\t.balign 8\n\t.quad %c2\n\t.popsection" :: "r" (least), "r" (*place), "S" (place) : "cc" : more);
  return 0;
more:
  return 1;
}
int cups(void) { return cup(&own_shelf, 0) + 10 * cup(&own_shelf, 4) + 100 * second(&shelves[1]) + 10000 * second(&own_shelf); }
int overs(int least) { return over(&own_shelf, 3, least) + 2 * over(&shelves[1], 2, least) + 4 * over(shelves, 0, least); }
void fill(int v) { own_shelf.cups[4] = v; }
long own_at(void) { return (long)&own_shelf; }
