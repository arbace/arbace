/* What a64-lr-kept.c's rule does not take (doc/core/SPEC.md §15.70): a statement that begins as those do, and by its text or its operands may not leave x30 as it was, or hands on
   what stood in it. Each ferry misses its landing in a way of its own; one comes home. Good C for the pinned gcc 15.2.0 (compiled, never run). Arbace's own, EPL-1.0. */
/* c2r-printed: home bank bell rings */
/* c2r-refuses: count_trips c2r-asm: the text names x30, of the frame, the stack or the way back: no rule for it on aarch64 yet (x30 is kept, but it isn't put back at the end from the register it was kept in) */
/* c2r-refuses: adrift it isn't put back at the end from the register it was kept in */
/* c2r-refuses: other_landing it isn't put back at the end from the register it was kept in */
/* c2r-refuses: turns_late it isn't put back at the end from the register it was kept in */
/* c2r-refuses: tells_where may be read after the statement */
/* c2r-refuses: logs_where may be read after the statement */
/* c2r-refuses: watched may be read after the statement */
/* c2r-refuses: lent may be read after the statement */
/* c2r-refuses: tells_none isn't told to the compiler */
/* c2r-refuses: passenger another operand, which may be in x30 */
/* c2r-refuses: ballast another operand, which may be in x30 */
/* c2r-refuses: rows_mid `add %1, %1, #1` stands between */
/* c2r-refuses: overshoots `bl . + 8` stands between */
/* c2r-refuses: calls_bank `bl bank` stands between */
/* c2r-refuses: half_ticket isn't a plain output of 8 bytes */
/* c2r-refuses: old_ticket isn't a plain output of 8 bytes */
/* c2r-refuses: low_half the text names w30 */
/* c2r-refuses: in_itself isn't a plain output of 8 bytes */
/* c2r-mutant: asm-lr-any */
/* c2r-mutant: asm-lr-lost */
typedef unsigned int u32;
typedef unsigned long u64;
u64 bank(u64 v) { return v + 2; }
u64 home(u64 v) { u64 at; asm volatile("mov %0, x30; bl . + 4; mov x30, %0" : "=&r" (at)); return v * 3; }

void adrift(void) { u64 at; asm volatile("mov %0, x30; bl . + 4" : "=&r" (at)); }
void other_landing(u64 v) { u64 at; asm volatile("mov %0, x30; bl . + 4; mov x30, %1" : "=&r" (at) : "r" (v)); }
/* (the copy back runs twice, and is no last line) */
void turns_late(void) { u64 at; asm volatile("mov %0, x30; .rept 2; bl . + 4; mov x30, %0; .endr" : "=&r" (at)); }
u64 tells_where(void) { u64 at; asm volatile("mov %0, x30; bl . + 4; mov x30, %0" : "=&r" (at)); return at; }
void logs_where(void) { static u64 at; asm volatile("mov %0, x30; bl . + 4; mov x30, %0" : "=&r" (at)); }
void watched(void) { volatile u64 at; asm volatile("mov %0, x30; bl . + 4; mov x30, %0" : "=&r" (at)); }
void lent(u64 at) { asm volatile("mov %0, x30; bl . + 4; mov x30, %0" : "=&r" (at)); }
void tells_none(void) { asm volatile("mov x12, x30; bl . + 4; mov x30, x12" : : : "x13"); }
u64 passenger(u64 v) { asm volatile("mov x12, x30; bl . + 4; mov x30, x12" : : "r" (v) : "x12"); return v; }
u64 ballast(u64 v) { u64 at; asm volatile("mov %0, x30; bl . + 4; mov x30, %0" : "=&r" (at) : "r" (v)); return v; }
u64 rows_mid(u64 v) { u64 at; asm volatile("mov %0, x30; bl . + 4; add %1, %1, #1; mov x30, %0" : "=&r" (at), "+r" (v)); return v; }
void overshoots(void) { u64 at; asm volatile("mov %0, x30; bl . + 8; nop; mov x30, %0" : "=&r" (at)); }
void calls_bank(void) { u64 at; asm volatile("mov %0, x30; bl bank; mov x30, %0" : "=&r" (at) : : "x0"); }
void half_ticket(void) { u32 at; asm volatile("mov %0, x30; bl . + 4; mov x30, %0" : "=&r" (at)); }
void old_ticket(void) { u64 at = 4; asm volatile("mov %0, x30; bl . + 4; mov x30, %0" : "+r" (at)); }
/* (an output of 8 bytes under %w: its lower half, which only w30 goes to; an assembler takes no `mov w0, x30`) */
void low_half(void) { u64 at; asm volatile("mov %w0, w30; bl . + 4; mov w30, %w0" : "=&r" (at)); }
/* one the shim cannot hold either, since it calls a function that is the Rust's alone: refused as c2r-asm, where the others are the shim's (shim:frame) */
static u64 trips;
static __attribute__((noinline)) u64 bell(u64 *of, u64 n) { u64 v = *of; asm("add %0, %0, %1" : "+r" (v) : "r" (n)); return v; }
static u64 rings(const u64 n) { return bell(&trips, n); }
u64 count_trips(void) { u64 at; asm volatile("mov %0, x30; bl . + 4" : "=&r" (at)); trips += rings(1); return trips; }
void in_itself(void) { register u64 at asm("x30"); asm volatile("mov %0, x30; bl . + 4; mov x30, %0" : "=&r" (at)); }
