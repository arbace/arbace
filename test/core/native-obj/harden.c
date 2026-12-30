/* The two hardenings a unit's options ask: a guard word above the frame's memory, compared before the return (-fstack-protector-strong; __stack_chk_guard, __stack_chk_fail),
   and the registers a function used left cleared (-fzero-call-used-regs=used-gpr), a result's own aside. A function that may have no guard, for it changes the word itself as
   a machine's start does, has none, nor has what it calls to stand in it. Our own writing: a cloakroom. */
/* nobj-opts: -fstack-protector-strong -mstack-protector-guard=global -fzero-call-used-regs=used-gpr */
/* nobj-opts-arm64: -fstack-protector-strong -fzero-call-used-regs=used-gpr */
/* nobj-regs: body */
/* nobj-mutant: guard-unread */
/* nobj-mutant: guard-bare */
/* nobj-mutant: clear-none */
/* nobj-mutant: clear-result */
/* nobj-mutant: clear-asm */
extern unsigned long __stack_chk_guard;
extern long look(const char *hooks, long n);
struct pair { long coat, hat; };
/* n of the 16 hooks, all of them at the most, and with more what lies above: noticed, and only when it returns */
long hang(const char *coats, long n) { char hooks[16] = { 0 }; for (long i = 0; i < n; i++) hooks[i] = coats[i]; return look(hooks, 16) + hooks[n & 15]; }
/* a name of the frame given away: guarded too */
long lend(long a) { long mine = a * 3; look((const char *) &mine, 8); return mine ^ a; }
/* no memory in the frame: nothing to guard */
long count(long a, long b) { long c = a * 7 + b, d = b * 5 - a; return (c ^ d) + (c & 12345) * (d | 3); }
/* no result: nothing is left */
void store(long *at, long v) { at[0] = v * 9; at[1] = v ^ 0x5555; }
/* two registers of result */
struct pair both(long a, long b) { struct pair p = { a * b + 1, a - b * 2 }; return p; }
/* early and late returns */
long early(long a, long b) { if (a > b) return b * 11; for (long i = 0; i < b; i++) a += i ^ b; if (a & 1) return a; return a * 2 + b; }
/* the attribute's word against the option */
__attribute__((zero_call_used_regs("skip"))) long skipped(long a, long b) { return a * 5 + b; }
static inline __attribute__((always_inline)) long seat(long v) { char row[16]; for (int i = 0; i < 16; i++) row[i] = v + i; __stack_chk_guard ^= v * 0x01010101; return look(row, 16); }
__attribute__((no_stack_protector)) long begin(long v) { char desk[8] = { 1, 2, 3 }; return seat(v) + look(desk, 8); }
/* what a callee leaves: on arm64 a call names x16 and x17, which the linker's way to it may change, on x86-64 nothing. gcc's rule, as that of the asm statement
   below; clang has neither, so what its object leaves in these two isn't asked */
extern void pour(void), dye(void);
#ifdef __clang__
const int gccs_rule = 0;
#else
const int gccs_rule = 1;
#endif
long poured(long a, long b) { pour(); return a + b * 5; }
/* registers that an asm statement says it changes, and doesn't name in its text */
#ifdef __aarch64__
long dyed(long a, long b) { __asm__ volatile("bl dye" : : : "x12", "x13", "x30", "cc", "memory"); return a ^ b * 3; }
#else
long dyed(long a, long b) { __asm__ volatile("call dye" : : : "r11", "cc", "memory"); return a ^ b * 3; }
#endif
/* nobj-no-steps: its program sets a handler of SIGABRT, for which musl blocks every signal, a step's too */
