/* K3-S7's road to the boot (doc/core/SPEC.md §15.20): what the kernel's macros write around the language: scoped_guard's loop, whose
   step jumps to a label that breaks it; wait_event's statement expression with a label of its own; a
   lock's return address given to a parameter nothing reads; a _Bool updated; a parameter named as an object another unit
   defines; a conditional of constants under an operator.
   Judged by core-kernel c2r-objects-judge against gcc's object of this file, linked with object-macros.main.c.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: step-break */
/* c2r-mutant: local-labels */
/* c2r-mutant: frame-dead */
/* c2r-mutant: bool-update */
/* c2r-mutant: shadow-extern */
/* c2r-mutant: cond-lit */
extern void trace(int);
extern int settings;
static int depth;
static inline int take(int k) { depth++; trace(k); return k; }
static inline void drop(int *k) { if (*k) { depth--; trace(-*k); } }
#define GLUE(a, b) a##b
#define LABEL(n) GLUE(guard_out_, n)
#define SCOPED_(k, L) for (int scope __attribute__((__cleanup__(drop))) = take(k); scope || !0; ({ goto L; })) if (0) { L: break; } else
#define SCOPED(k) SCOPED_(k, LABEL(__LINE__))

int guarded(int n) {
  int sum = 0;
  SCOPED(1) { sum += depth; if (n == 1) return sum * 10 + depth; }
  for (int i = 0; i < n; i++) {
    SCOPED(2) {
      if (i == 1) continue;
      SCOPED(3) sum += depth * 10;
      if (i == 3) break;
      sum++;
    }
    if (i == 4) break;
  }
  return sum * 10 + depth;
}

static int ticks;
#define WAIT(cond, stop) ({ __label__ out; int r = 7; for (;;) { if (cond) break; if (stop) { r = -1; goto out; } ticks++; } trace(ticks); out: r; })
int waits(int a, int b) {
  ticks = 0;
  int x = WAIT(ticks > a, ticks > b);
  return x * 100 + ticks;
}

static int locked(int *p, unsigned long ip) { return (*p)++; }
int try_lock(int *p) { return locked(p, (unsigned long)__builtin_return_address(0)) == 0; }

struct flags { _Bool any; };
int flagged(int a, int b) {
  struct flags f = { 0 };
  _Bool all = 1;
  f.any |= a & 6;
  all &= b;
  all ^= 2;
  f.any += a;
  return f.any * 10 + all;
}

int configure(int settings) { return settings + 1; }
int configured(void) { return configure(settings); }

/* a size that is a statement's constant conditional, then arithmetic on it (COMMAND_LINE_SIZE's shape) */
#define SIZE() ({ int big = sizeof(long) > 4; big; }) ? 1021UL : 23UL
unsigned long room(unsigned long used) { return (SIZE()) - 21 - used; }
unsigned long pick(int v) { return (v ? v > 9 ? 5UL : 6UL : 7UL) * 3; }
unsigned mask(int v) { return v ? 0 : (sizeof(long) - 9) / 1; }
unsigned low(int v) { return v ? 1UL : 18446744073709551615UL; }
