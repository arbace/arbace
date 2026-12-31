/* A structure or a union of 4 or 8 bytes as an operand of an asm statement, whole in one general register (doc/core/SPEC.md §15.70). A dyer's shop: what the statement writes must reach
   every part of the object, and what it reads must be all of its bytes, those that no part has too. For aarch64; what is refused is in a64-whole-refused.c. Arbace's own, EPL-1.0. */
/* c2r-text: MaybeUninit<u32> */
/* c2r-text: MaybeUninit<u64> */
/* c2r-text: inout(reg) */
/* c2r-mutant: asm-whole-out */
/* c2r-mutant: asm-whole-in */
/* c2r-mutant: asm-whole-before */
/* c2r-plan-mutants: asm-whole-out asm-whole-in asm-whole-before */
/* c2r-plan-apart: store */
/* c2r-machine: :asm-text */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long u64;

union dye { u32 all; struct { u8 red, green, blue, salt; } of; u16 half[2]; };
struct vat { u32 litres; u16 days; u8 stirred[2]; };
/* (three bytes that no part has) */
struct skein { u8 colour; u32 metres; };
struct knot { u32 loops : 5, turns : 11, ends : 16; };
struct __attribute__((packed)) crate { u8 mark; struct vat vat; union dye dye; };
enum cloth { WOOL, LINEN };
struct bolt { enum cloth cloth; int ells; };
union dye shelf;

/* written alone: read by its parts */
u32 mix(u32 recipe)
{
  union dye d;
  asm("rev %w0, %w1" : "=r" (d) : "r" (recipe));
  return d.of.red + 3 * d.of.green + 5 * d.of.blue + 7 * d.of.salt + d.half[1];
}
/* written early, beside two scalars, and one object in memory */
u64 steep(u64 *kettle, u16 pinch)
{
  struct vat v;
  u64 was;
  asm volatile("ldr %1, %2\n\tadd %0, %1, %w3, uxth #2\n\tstr %0, %2" : "=&r" (v), "=&r" (was), "+Q" (*kettle) : "r" (pinch));
  return (was ^ v.litres) + v.days * 1000ul + v.stirred[1];
}
/* read and written behind a pointer */
void stir(struct vat *v, u64 by) { asm("add %0, %0, %1\n\tror %0, %0, #8" : "+r" (*v) : "r" (by)); }
/* read alone, all of it: the bytes between its parts as they were set */
u64 weigh(const struct skein *s) { u64 w; asm("eor %0, %1, %1, lsr #7" : "=r" (w) : "r" (*s)); return w; }
/* two parameters with parts of a few bits */
u32 tie(struct knot k, struct knot other)
{
  asm("add %w0, %w0, %w1, lsl #3" : "+r" (other) : "r" (k));
  return other.loops + 100 * other.turns + 10000 * other.ends;
}
/* under their alignment, both ways; an element of a row by its number */
u32 pack(struct crate *row, int n, const struct crate *from)
{
  asm("rev16 %w0, %w0" : "+r" (row[n].dye));
  asm("rev32 %0, %1" : "=r" (row[n].vat) : "r" (from[n - 1].vat));
  return row[n].dye.all;
}
/* an object of the file; signed parts and an enumeration's. (Its first statement's two registers may be one: gcc makes them one or two as the lines about it fall.) */
u32 store(int ells)
{
  struct bolt b = { LINEN, ells };
  asm("mov %w0, %w1" : "=r" (shelf) : "r" (ells));
  asm("neg %0, %0" : "+r" (b));
  return b.cloth ^ (u32)b.ells ^ shelf.half[0];
}
/* the object in memory is the one in the register: read before the statement, stored after it */
u32 rinse(int same, u32 water)
{
  union dye d = { water }, spare = { 9 }, *at = same ? &d : &spare;
  asm volatile("ldr w9, %1\n\tadd w9, w9, #1\n\tstr w9, %1\n\tadd %w0, %w0, w9, lsl #4" : "+r" (d), "+Q" (*at) : : "x9");
  return d.all * 3 + spare.all;
}
