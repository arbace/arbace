/* x86-64, where a kernel opens user memory to itself (stac, till clac): a function that says inline is laid into its caller there whatever its size (in_), for objtool lets no function be called;
   one that can't be is named with its reason in the unit's row (out_). Elsewhere --place-always leaves such a one a function (after_). The two words stand in a section that never runs.
   Our own writing.
   nobj-with: --regs body --place-always
   nobj-opts: -mno-sse
   nobj-absent: in_[a-z]*$
   nobj-symbol: after_shut
   nobj-symbol: after_arms
   nobj-symbol: after_never
   nobj-row: called where user memory is open: out_plain (in plain: C doesn't say inline of it) out_turns (in turns: it calls itself)$
   nobj-mutant: open-apart
   nobj-mutant: open-ways
   nobj-mutant: open-round
   nobj-mutant: open-shut
   nobj-mutant: open-silent */
#define ALT(w) asm volatile("nop\n\t.pushsection .text.never,\"ax\",@progbits\n\t" w "\n\t.popsection" ::: "memory")
static inline __attribute__((__always_inline__)) void unlock(void) { ALT("stac"); }
static inline __attribute__((__always_inline__)) void lock(void) { ALT("clac"); }
extern unsigned notes;
/* each too large for --place-small, were it asked */
#define BODY(k) { int i, s = k; for (i = 0; i < (a & 7); i++) { s = s * 31 + (a ^ i); if (s & 64) s -= i * k; else s ^= notes; } return s + (s >> 3) * k; }
static inline int in_way(int a) BODY(3)
static inline int in_deep(int a) BODY(5)
static inline int in_outer(int a) { int r = in_deep(a) - in_deep(a + 1); return r * r + in_way(r); }
static inline int in_label(int a) BODY(7)
static inline int in_fault(int a) BODY(9)
static inline int in_round(int a) BODY(11)
static inline int in_ways(int a) BODY(13)
static inline int in_big(int a) BODY(15)
struct two { long a, b; };
static inline struct two in_pair(int a) { struct two t = {in_big(a), a}; if (a > 5) t.b = notes; return t; }
static inline unsigned __int128 in_wide(unsigned __int128 a) { return a * a + notes; }
static inline int after_shut(int a) BODY(17)
static inline int after_arms(int a) BODY(19)
static inline int after_never(int a) BODY(21)
static __attribute__((__noinline__)) int out_plain(int a) { return a * 3 + notes; }
static inline int out_turns(int a) { return a < 2 ? notes : out_turns(a - 1) * 3 + out_turns(a - 2); }
int straight(int a) { int r; unlock(); r = in_outer(a) + in_way(a + 2); lock(); return r + after_shut(r) + after_shut(a); }
/* open at the label, though what stands before it is shut */
int label(int a) { int r = a; unlock(); if (a & 1) goto out; r += 4; lock(); return r + after_shut(a); out: r = in_label(r); lock(); return r; }
/* an asm statement's own jump */
int fault(int a) { unlock(); asm goto("testl $2, %0\n\tjnz %l1" : : "r"(a) : "cc" : bad); lock(); return a; bad: a = in_fault(a); lock(); return a - 1; }
/* open when the loop comes round */
int round_(int a) { int i, r = 0; for (i = 0; i < 4; i++) { r += in_round(a + i); if (i == 1) unlock(); } lock(); return r; }
/* open by one arm, by a switch's way; shut by both arms */
int arms(int a) { int r = 0; if (a & 2) unlock(); else r = 1; r += in_ways(a); if (a & 1) { lock(); r++; } else lock(); r += after_arms(r); switch (a) { case 1: unlock(); case 2: r += in_ways(r); lock(); break; default: r--; } return r + after_arms(a); }
int plain(int a) { unlock(); a = out_plain(a); lock(); return a; }
int turns(int a) { unlock(); a = out_turns(a & 7); lock(); return a; }
/* two words in registers, and a wide integer */
int wide(int a) { struct two t; unsigned __int128 w; unlock(); t = in_pair(a); w = in_wide(t.a); lock(); return t.a + t.b * 3 + (int) (w >> 60) + after_shut(a); }
int never(int a) { return after_never(a) - after_never(a + 1); }
