/* A statement that stores the registers as they stand, for aarch64 (doc/core/SPEC.md §15.69): x29 and x30 beside x0 to x28. What stands in them is the compiler's, in C
   and in Rust; that a store of all of them takes theirs too is the statement's. In what order they go, by which of the stores and at what kind of address is nothing to it:
   a photograph from the top down in pairs, its lower half first, and a cupboard, even drawers first. The photograph's statement does two things that c2r allows one after the other, each by a rule of its own:
   it stores all the registers, and it reads the stack pointer into another one, whose last four bits, 0, go into the sum. One register fewer, and a word of the frame's in any other instruction, is
   refused: a64-refused.c. Arbace's own, EPL-1.0. */
/* c2r-printed: photograph cupboard */
/* c2r-text: stp x30, x29, [{ */
/* c2r-text: stur fp, [x11, #232] */
/* c2r-text: "mov {sum:x}, sp" */
/* c2r-text: options(nostack) */
typedef unsigned long u64;

/* x30 first and x0 last; two registers are given numbers to be found again, in the picture and in what the function gives: their sum, and what sp has over a multiple of 16, nothing */
struct photo { u64 faces[31], end; };
#define FACES(left, right, at) "\n\tstp x" #left ", x" #right ", [%[film], " #at "]"
u64 photograph(struct photo *of)
{
  u64 sum;
  asm volatile("mov x24, #2400\n\tmov x7, #700"
    FACES(14, 13, 128) FACES(12, 11, 144) FACES(10, 9, 160) FACES(8, 7, 176) FACES(6, 5, 192) FACES(4, 3, 208) FACES(2, 1, 224) "\n\tstr x0, [%[film], 240]"
    FACES(30, 29, 0) FACES(28, 27, 16) FACES(26, 25, 32) FACES(24, 23, 48) FACES(22, 21, 64) FACES(20, 19, 80) FACES(18, 17, 96) FACES(16, 15, 112)
    "\n\tmov %[sum], sp\n\tand %[sum], %[sum], #15\n\tadd %[sum], %[sum], x24\n\tadd %[sum], %[sum], x7"
    : [sum] "=&r" (sum) : [film] "r" (of) : "x7", "x24", "memory");
  return sum;
}

/* a drawer for each register, by its number; the cupboard stands in a register of a name, so that its own word is known too */
#define DRAWER(store, who, at) store " " who ", [x11, #" #at "]\n\t"
void cupboard(u64 *drawers)
{
  register u64 *wood asm("x11") = drawers;
  asm volatile(
    DRAWER("str", "x0", 0) DRAWER("str", "x2", 16) DRAWER("str", "x4", 32) DRAWER("str", "x6", 48) DRAWER("str", "x8", 64) DRAWER("str", "x10", 80)
    DRAWER("str", "x12", 96) DRAWER("str", "x14", 112) DRAWER("str", "x16", 128) DRAWER("str", "x18", 144) DRAWER("str", "x20", 160)
    DRAWER("str", "x22", 176) DRAWER("str", "x24", 192) DRAWER("str", "x26", 208) DRAWER("str", "x28", 224) DRAWER("str", "lr", 240)
    DRAWER("stur", "fp", 232) DRAWER("stur", "x27", 216) DRAWER("stur", "x25", 200) DRAWER("stur", "x23", 184) DRAWER("stur", "x21", 168)
    DRAWER("stur", "x19", 152) DRAWER("stur", "x17", 136) DRAWER("stur", "x15", 120) DRAWER("stur", "x13", 104) DRAWER("stur", "x11", 88)
    DRAWER("stur", "x9", 72) DRAWER("stur", "x7", 56) DRAWER("stur", "x5", 40) DRAWER("stur", "x3", 24) DRAWER("stur", "x1", 8)
    : : "r" (wood) : "memory");
}
