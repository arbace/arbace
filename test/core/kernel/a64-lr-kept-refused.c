/* What a64-lr-kept.c's rule does not take (doc/core/SPEC.md §15.70): each statement keeps x30, and by its text or its operands may not leave it as it was, or hands on what stood in it. Every one looks after the way
   back in a manner of its own, on the stack, twice, by a sum; one does as the rule asks. Good C for the pinned gcc 15.2.0 (compiled, never run). Arbace's own. */
/* c2r-printed: ashore bank ripple rings */
/* c2r-refuses: count_rings c2r-asm: the text names x30, of the frame, the stack or the way back: no rule for it on aarch64 yet (x30 is kept, but it isn't put back at the end from the register it was kept in) */
/* c2r-refuses: under_a_stone it isn't put back at the end from the register it was kept in */
/* c2r-refuses: in_both_hands it isn't put back at the end from the register it was kept in */
/* c2r-refuses: by_a_sum it isn't put back at the end from the register it was kept in */
/* c2r-refuses: round_and_round it isn't put back at the end from the register it was kept in */
/* c2r-refuses: tells_where may be read after the statement */
/* c2r-refuses: writes_down may be read after the statement */
/* c2r-refuses: watched may be read after the statement */
/* c2r-refuses: borrowed may be read after the statement */
/* c2r-refuses: tells_another isn't told to the compiler */
/* c2r-refuses: with_a_child another operand, which may be in x30 */
/* c2r-refuses: with_a_basket another operand, which may be in x30 */
/* c2r-refuses: counts_a_step `add %1, %1, #1` stands between */
/* c2r-refuses: two_at_once `bl . + 8` stands between */
/* c2r-refuses: calls_bank `bl bank` stands between */
/* c2r-refuses: half_a_note isn't a plain output of 8 bytes */
/* c2r-refuses: old_note isn't a plain output of 8 bytes */
/* c2r-refuses: low_half the text names w30 */
/* c2r-refuses: in_itself isn't a plain output of 8 bytes */
/* c2r-mutant: asm-lr-any */
/* c2r-mutant: asm-lr-lost */
typedef unsigned int u32;
typedef unsigned long u64;
u64 bank(u64 v) { return v + 2; }
u64 ashore(u64 v) { u64 at; asm volatile("mov %0, x30; mov x30, %0" : "=r" (at)); return v * 3; }

/* on the stack, twice, by a sum, in a loop whose end is the last line */
void under_a_stone(void) { u64 at; asm volatile("mov %0, x30; str %0, [sp, #-16]!; bl . + 4; ldr x30, [sp], #16" : "=&r" (at)); }
void in_both_hands(void) { u64 left, right; asm volatile("mov %0, x30; mov %1, %0; bl . + 4; mov x30, %1" : "=&r" (left), "=&r" (right)); }
void by_a_sum(void) { u64 at; asm volatile("mov %0, x30; bl . + 4; add x30, %0, #0" : "=&r" (at)); }
void round_and_round(void) { u64 at; asm volatile("mov %0, x30; .rept 2; nop; mov x30, %0; .endr" : "=r" (at)); }
/* put back, but the number is anybody's to read */
u64 tells_where(void) { u64 at; asm volatile("mov %0, x30; nop; mov x30, %0" : "=r" (at)); return at; }
void writes_down(void) { static u64 at; asm volatile("mov %0, lr; mov lr, %0" : "=r" (at)); }
void watched(void) { volatile u64 at; asm volatile("mov %0, x30; .rept 4; nop; .endr; mov x30, %0" : "=r" (at)); }
void borrowed(u64 at) { asm volatile("mov %0, lr; bl . + 4; mov lr, %0" : "=&r" (at)); }
/* the register that isn't told, and operands that x30 may hold */
void tells_another(void) { asm volatile("mov x9, x30; mov x30, x9" : : : "x10"); }
u64 with_a_child(u64 v) { asm volatile("mov x9, lr; nop; mov lr, x9" : : "r" (v) : "x9"); return v; }
u64 with_a_basket(u64 v) { u64 at; asm volatile("mov %0, x30; nop; nop; mov x30, %0" : "=&r" (at) : "r" (v)); return v; }
/* what stands between */
u64 counts_a_step(u64 v) { u64 at; asm volatile("mov %0, x30; add %1, %1, #1; mov x30, %0" : "=&r" (at), "+r" (v)); return v; }
void two_at_once(void) { u64 at; asm volatile("mov %0, x30; bl . + 8; nop; mov x30, %0" : "=&r" (at)); }
void calls_bank(void) { u64 at; asm volatile("mov %0, x30; bl bank; mov x30, %0" : "=&r" (at) : : "x0"); }
/* no plain output of 8 bytes; under %w it is one, but its lower half, which only w30 goes to: an assembler takes no `mov w0, x30` */
void half_a_note(void) { u32 at; asm volatile("mov %0, x30; mov x30, %0" : "=r" (at)); }
void old_note(void) { u64 at = 4; asm volatile("mov %0, x30; nop; mov x30, %0" : "+r" (at)); }
void low_half(void) { u64 at; asm volatile("mov %w0, w30; mov w30, %w0" : "=r" (at)); }
void in_itself(void) { register u64 at asm("x30"); asm volatile("mov %0, x30; mov x30, %0" : "=r" (at)); }
/* one the shim cannot hold either, since it calls a function that is the Rust's alone: refused as c2r-asm, where the others are the shim's (shim:frame) */
static u64 rung;
static __attribute__((noinline)) u64 ripple(u64 *of, u64 n) { u64 v = *of; asm("add %0, %0, %1" : "+r" (v) : "r" (n)); return v; }
static u64 rings(const u64 n) { return ripple(&rung, n); }
u64 count_rings(void) { u64 at; asm volatile("mov %0, x30; adr x30, ." : "=&r" (at)); rung += rings(1); return rung; }
