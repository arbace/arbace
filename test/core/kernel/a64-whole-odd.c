/* A structure of 4 bytes that gcc 15.2.0 takes in no register, since a member of it has a size of 3 (doc/core/SPEC.md §15.70): c2r refuses its functions by that member, however deep it
   lies. A stamp's three letters. (gcc says it of the first function alone; asked for `deeper` by itself it says the same.) Arbace's own, EPL-1.0. */
/* c2r-gcc-refuses: 1 impossible constraint in 'asm' */
/* c2r-printed: whole bell chime */
/* c2r-refuses: count c2r-asm: the operand m of constraint =r, its type in no one general register (a structure or union: a member of 3 bytes) */
/* c2r-refuses: deeper (a structure or union: a member of 3 bytes) */
typedef unsigned int u32;
struct mark { char letters[3], inked; };
struct sheet { struct { char letters[3]; } corner; char inked; u32 no; };
struct seal { char letters[4]; };

void whole(struct seal *s) { asm("mov %w0, #1" : "=r" (*s)); }
void deeper(struct sheet *s) { asm("mov %0, #1" : "=r" (*s)); }
static u32 rung;
static __attribute__((noinline)) u32 bell(u32 *of, u32 n) { u32 v = *of; asm("add %w0, %w0, %w1" : "+r" (v) : "r" (n)); return v; }
static u32 chime(const u32 n) { return bell(&rung, n); }
u32 count(void) { struct mark m; asm("mov %w0, #1" : "=r" (m)); rung += chime(m.inked); return rung; }
