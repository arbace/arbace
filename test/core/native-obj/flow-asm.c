/* Our own writing: what an asm statement gives a local in a register is written there and nowhere else: before it, and behind a later store, the local's value is known, and the call that
 * must not be there isn't. Behind the asm statement, on each way out of one that jumps, and from a loop's second turn on it is unknown; so is one the statement has in memory.
 * nobj-no-undef: never
 * nobj-mutant: flow-asm:found
 * nobj-mutant-arm64: flow-asm:found
 */
extern void never (void) __attribute__ ((error ("reached")));
#ifdef __aarch64__
#define MOVE "mov %w0, %w1"
#define MOVE_JUMP "mov %w0, %w1; cbnz %w1, %l2"
#define STORE "str %w1, %0"
#else
#define MOVE "movl %1, %0"
#define MOVE_JUMP "movl %1, %0; testl %1, %1; jne %l2"
#define STORE "movl %1, %0"
#endif
int before (int n) { int k = 4; if (k != 4) never (); __asm__ (MOVE : "=r" (k) : "r" (n)); if (k == 4) return 1; return 2; }
int later (int n) { int k; __asm__ (MOVE : "=r" (k) : "r" (n)); int r = k; k = 0; if (k) never (); return r + 1; }
int turns (int n) { int r = 0, k = 0; if (k) never (); for (int i = 0; i < 3; i++) { if (k) r += 10; else r++; __asm__ (MOVE : "=r" (k) : "r" (n)); } return r; }
int jumps (int n) { int k = 0; if (k) never (); __asm__ goto (MOVE_JUMP : "=r" (k) : "r" (n) : "cc" : out); if (k) return 5; return 6; out: if (k) return 1; return 2; }
int memory (int n) { int k = 0; __asm__ (STORE : "=m" (k) : "r" (n)); if (k) return 1; return 2; }
/* what a guard says, which no pass behind the walk knows */
int guarded (int n) { int r = 0; if (n > 2) { if (n < 1) never (); r = n; } __asm__ (MOVE : "=r" (n) : "r" (r)); if (n < 1) return r + 50; return r + n; }
