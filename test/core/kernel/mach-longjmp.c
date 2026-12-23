/* The source of mach-ISA-longjmp{,-dead,-below,-sig,-alt,-thread,-x87save,-altin,-altdead,-altagain}.s (doc/core/SPEC.md §44.14), by PART; bin/lib/core/mach-longjmp-rows compiles them with
   the pinned clang. setjmp, longjmp and sigsetjmp are musl 1.2.6's (src/setjmp/ISA, src/signal/ISA; LICENSE.md), by their instructions: the frames
   they leave are what is judged. Each program ends with 0 or the number of the first step that is wrong. */
typedef unsigned long u64;
typedef struct { u64 r[32]; u64 fl, pad, ss[16]; } jmp_buf[1];
#define NI __attribute__((noinline))
int setjmp(jmp_buf) __attribute__((returns_twice));
int sigsetjmp(jmp_buf, int) __attribute__((returns_twice));
void longjmp(jmp_buf, int) __attribute__((noreturn));
#if defined(__x86_64__)
enum { N_write = 1, N_mask = 14, N_action = 13, N_kill = 62, N_pid = 39, N_exit = 231, N_gettid = 186, N_yield = 24, N_futex = 202 };
__asm__(".text\n.globl _start\n_start:\n xorl %ebp, %ebp\n andq $-16, %rsp\n call main\n movl %eax, %edi\n movl $231, %eax\n syscall\n ud2\n"
".type setjmp,@function\nsetjmp:\n movq %rbx, (%rdi)\n movq %rbp, 8(%rdi)\n movq %r12, 16(%rdi)\n movq %r13, 24(%rdi)\n movq %r14, 32(%rdi)\n movq %r15, 40(%rdi)\n"
" leaq 8(%rsp), %rdx\n movq %rdx, 48(%rdi)\n movq (%rsp), %rdx\n movq %rdx, 56(%rdi)\n xorl %eax, %eax\n ret\n"
".type longjmp,@function\nlongjmp:\n xorl %eax, %eax\n cmpl $1, %esi\n adcl %esi, %eax\n movq (%rdi), %rbx\n movq 8(%rdi), %rbp\n movq 16(%rdi), %r12\n movq 24(%rdi), %r13\n"
" movq 32(%rdi), %r14\n movq 40(%rdi), %r15\n movq 48(%rdi), %rsp\n jmpq *56(%rdi)\n"
".type sigsetjmp,@function\nsigsetjmp:\n testl %esi, %esi\n jz 1f\n popq 64(%rdi)\n movq %rbx, 80(%rdi)\n movq %rdi, %rbx\n call setjmp\n"
" pushq 64(%rbx)\n movq %rbx, %rdi\n movl %eax, %esi\n movq 80(%rbx), %rbx\n jmp sigsetjmp_tail\n1: jmp setjmp\n");
static long sys(long n, long a, long b, long c, long d) {
  register long r10 __asm__("r10") = d; long r;
  __asm__ volatile("syscall" : "=a"(r) : "a"(n), "D"(a), "S"(b), "d"(c), "r"(r10) : "rcx", "r11", "memory");
  return r;
}
void restorer(void); __asm__(".type restorer,@function\nrestorer:\n movl $15, %eax\n syscall\n ud2\n");
#elif defined(__aarch64__)
enum { N_write = 64, N_mask = 135, N_action = 134, N_kill = 129, N_pid = 172, N_exit = 94, N_gettid = 178, N_yield = 124, N_futex = 98 };
__asm__(".text\n.globl _start\n_start:\n mov x29, #0\n mov x30, #0\n bl main\n mov x8, #94\n svc #0\n brk #1\n"
".type setjmp,%function\nsetjmp:\n stp x19, x20, [x0,#0]\n stp x21, x22, [x0,#16]\n stp x23, x24, [x0,#32]\n stp x25, x26, [x0,#48]\n stp x27, x28, [x0,#64]\n stp x29, x30, [x0,#80]\n"
" mov x2, sp\n str x2, [x0,#104]\n stp d8, d9, [x0,#112]\n stp d10, d11, [x0,#128]\n stp d12, d13, [x0,#144]\n stp d14, d15, [x0,#160]\n mov x0, #0\n ret\n"
".type longjmp,%function\nlongjmp:\n ldp x19, x20, [x0,#0]\n ldp x21, x22, [x0,#16]\n ldp x23, x24, [x0,#32]\n ldp x25, x26, [x0,#48]\n ldp x27, x28, [x0,#64]\n ldp x29, x30, [x0,#80]\n"
" ldr x2, [x0,#104]\n mov sp, x2\n ldp d8, d9, [x0,#112]\n ldp d10, d11, [x0,#128]\n ldp d12, d13, [x0,#144]\n ldp d14, d15, [x0,#160]\n cmp w1, 0\n csinc w0, w1, wzr, ne\n br x30\n"
".type sigsetjmp,%function\nsigsetjmp:\n cbz x1, setjmp\n str x30, [x0,#176]\n str x19, [x0,#192]\n mov x19, x0\n bl setjmp\n"
" mov w1, w0\n mov x0, x19\n ldr x30, [x0,#176]\n ldr x19, [x0,#192]\n b sigsetjmp_tail\n");
static long sys(long n, long a, long b, long c, long d) {
  register long x8 __asm__("x8") = n, x0 __asm__("x0") = a, x1 __asm__("x1") = b, x2 __asm__("x2") = c, x3 __asm__("x3") = d;
  __asm__ volatile("svc #0" : "+r"(x0) : "r"(x8), "r"(x1), "r"(x2), "r"(x3) : "memory");
  return x0;
}
void restorer(void); __asm__(".type restorer,%function\nrestorer:\n mov x8, #139\n svc #0\n brk #1\n");
#else
enum { N_write = 64, N_mask = 135, N_action = 134, N_kill = 129, N_pid = 172, N_exit = 94, N_gettid = 178, N_yield = 124, N_futex = 98 };
#define S(i, o) " sd s" #i ", " #o "(a0)\n"
#define L(i, o) " ld s" #i ", " #o "(a0)\n"
#define FS(i, o) " fsd fs" #i ", " #o "(a0)\n"
#define FL(i, o) " fld fs" #i ", " #o "(a0)\n"
#define ALL(S) S(0, 0) S(1, 8) S(2, 16) S(3, 24) S(4, 32) S(5, 40) S(6, 48) S(7, 56) S(8, 64) S(9, 72) S(10, 80) S(11, 88)
#define ALLF(S) S(0, 112) S(1, 120) S(2, 128) S(3, 136) S(4, 144) S(5, 152) S(6, 160) S(7, 168) S(8, 176) S(9, 184) S(10, 192) S(11, 200)
__asm__(".text\n.globl _start\n_start:\n call main\n li a7, 94\n ecall\n unimp\n"
".type setjmp,%function\nsetjmp:\n" ALL(S) " sd sp, 96(a0)\n sd ra, 104(a0)\n" ALLF(FS) " li a0, 0\n ret\n"
".type longjmp,%function\nlongjmp:\n" ALL(L) " ld sp, 96(a0)\n ld ra, 104(a0)\n" ALLF(FL) " seqz a0, a1\n add a0, a0, a1\n ret\n"
".type sigsetjmp,%function\nsigsetjmp:\n bnez a1, 1f\n tail setjmp\n1: sd ra, 208(a0)\n sd s0, 224(a0)\n mv s0, a0\n call setjmp\n mv a1, a0\n mv a0, s0\n ld s0, 224(a0)\n ld ra, 208(a0)\n tail sigsetjmp_tail\n");
static long sys(long n, long a, long b, long c, long d) {
  register long a7 __asm__("a7") = n, a0 __asm__("a0") = a, a1 __asm__("a1") = b, a2 __asm__("a2") = c, a3 __asm__("a3") = d;
  __asm__ volatile("ecall" : "+r"(a0) : "r"(a7), "r"(a1), "r"(a2), "r"(a3) : "memory");
  return a0;
}
#endif
__attribute__((used)) int sigsetjmp_tail(jmp_buf b, int r) { sys(N_mask, 2, r ? (long)b->ss : 0, r ? 0 : (long)b->ss, 8); return r; }
static long opaque(long x) { __asm__("" : "+r"(x)); return x; }
#define CHECK(n, c) do { if (!(c)) return n; } while (0)
static jmp_buf A, B;

#if PART == 1
/* frames between the jump and its landing; each changes registers a callee saves, and would do more were it come back to */
static volatile int came_back;
NI static long deep(int n, long x, long y, long z) {
  if (n == 0) longjmp(A, (int)x);
  long r = deep(n - 1, opaque(x), y * 3 + n, z ^ y) + y * z;
  came_back++;
  return r + opaque(y) + x;
}
NI static int over(int n, int v, long k) { /* k, m, d held over the jump */
  long m = opaque(k * 5); double d = (double)opaque(k) / 4; volatile int times = 0; int r = setjmp(A);
  times++;
  if (r == 0) { deep(n, v, k + 1, k + 2); return -1; }
  if (times != 2 || m != k * 5 || d * 4 != (double)k) return -2;
  return r;
}
NI static int twice(void) { /* three jumps through one buffer */
  volatile int n = 0; int r = setjmp(A);
  if (r != n) return -1;
  if (n < 3) { n++; deep(n, n, 7, 9); }
  return n;
}
/* each activation has a buffer of its own; the last jumps to the frame WANT: those above it are gone, those below go on */
struct link { jmp_buf b; struct link *up; int depth; };
NI static int nest(struct link *up, int depth, int want) {
  struct link l; l.up = up; l.depth = depth; int r = setjmp(l.b);
  if (r) return r + depth * 100;
  if (depth == 6) { struct link *p = &l; while (p->depth != want) p = p->up; longjmp(p->b, 5); }
  r = nest(&l, depth + 1, want);
  return r + 1;
}
/* the inner of two buffers first, then the outer, from a function called through a pointer */
NI static void jump_b(long v) { longjmp(B, (int)v); }
NI static void jump_a(long v) { longjmp(A, (int)v); }
static void (*volatile through)(long);
NI static int inner(void) { int r = setjmp(B); if (r == 0) { through = jump_b; through(3); } through = jump_a; through(r + 1); return 0; }
NI static int two(void) { int r = setjmp(A); if (r == 0) { inner(); return -1; } return r; }
NI static int again(void) { /* two landings in one function */
  volatile int s = 0; int r = setjmp(A);
  if (r == 0) deep(2, 11, 1, 1);
  s = s * 10 + (r == 11);
  r = setjmp(B);
  if (r == 0) jump_b(12);
  s = s * 10 + (r == 12);
  return s;
}
int main(void) {
  CHECK(1, over(0, 4, 21) == 4);
  CHECK(2, over(1, 6, 22) == 6);
  CHECK(3, over(5, 7, 23) == 7);
  CHECK(4, over(1, 0, 24) == 1);
  CHECK(5, over(3, -9, 25) == -9);
  CHECK(6, twice() == 3);
  CHECK(7, nest(0, 1, 6) == 605 + 5);
  CHECK(8, nest(0, 1, 3) == 305 + 2);
  CHECK(9, nest(0, 1, 1) == 105);
  CHECK(10, two() == 4);
  CHECK(11, again() == 11);
  CHECK(12, came_back == 0);
  return 0;
}

#elif PART == 2
/* a buffer whose function has returned: C has no such jump (7.13.2.1), and the core names it */
NI static int gone(void) { return setjmp(A); }
NI static int other(long x) { volatile long t[8]; t[x & 7] = x; if (t[x & 7] == 2) longjmp(A, 1); return (int)t[0]; }
int main(void) { if (gone()) return 1; sys(N_write, 1, (long)"ok\n", 3, 0); return 2 + other(opaque(2)); }

#elif PART == 4
/* the same function's activation above it is alive, the one the buffer names is gone: its stack pointer lies below the live one's own */
NI static void jump(void) { longjmp(A, 1); }
NI static int rec(int n) { volatile long t[4]; t[n & 3] = n; if (n) { int r = setjmp(A); return r + (int)t[n & 3] - n; } rec((int)opaque(1)); jump(); return 1; }
int main(void) { sys(N_write, 1, (long)"ok\n", 3, 0); return rec((int)opaque(0)); }

#elif PART == 3
struct act { void (*h)(int);
#if defined(__x86_64__) || defined(__aarch64__)
  u64 fl; void (*re)(void); u64 mask; };
#define ACT(h, m) { h, 0x4000000, restorer, m }
#else
  u64 fl; u64 mask; };
#define ACT(h, m) { h, 0, m }
#endif
static volatile int ran, second;
static u64 blocked(void) { u64 m = 0; sys(N_mask, 0, 0, (long)&m, 8); return m; }
NI static void leave(int s) { ran++; longjmp(A, s); }
NI static void on_usr1(int s) { leave(s); }
NI static void on_usr2(int s) { second++; }
NI static void self(int s) { sys(N_kill, sys(N_pid, 0, 0, 0, 0), s, 0, 0); }
NI static int out(int save, long k) { long m = opaque(k * 3); int r = sigsetjmp(A, save); if (r == 0) { self(10); return -1; } return m == k * 3 ? r : -2; }
int main(void) {
  struct act a = ACT(on_usr1, 0), b = ACT(on_usr2, 0); u64 both = 1ul << 9 | 1ul << 11, none = 0;
  CHECK(1, sys(N_action, 10, (long)&a, 0, 8) == 0 && sys(N_action, 12, (long)&b, 0, 8) == 0);
  CHECK(2, out(1, 5) == 10 && ran == 1);  /* the mask saved: SIGUSR1 is not blocked after it */
  CHECK(3, blocked() == 0);
  CHECK(4, out(1, 6) == 10 && ran == 2 && blocked() == 0); /* so it runs again */
  CHECK(5, out(0, 7) == 10 && ran == 3);  /* not saved: it stays as the handler had it */
  CHECK(6, blocked() == 1ul << 9);
  CHECK(7, sys(N_mask, 2, (long)&none, 0, 8) == 0 && blocked() == 0);
  self(12); CHECK(8, second == 1);        /* the next signal runs and comes back */
  /* both let go at one call's end: SIGUSR2's handler first, whose frame is on top, then SIGUSR1's, which leaves */
  CHECK(9, sys(N_mask, 2, (long)&both, 0, 8) == 0); self(10); self(12);
  int r = sigsetjmp(A, 1);
  if (r == 0) { sys(N_mask, 2, (long)&none, 0, 8); return 10; }
  CHECK(11, r == 10 && ran == 4 && second == 2 && blocked() == both);
  /* SIGUSR2's leaves instead: SIGUSR1's, set up under it, never runs */
  a.h = on_usr2; b.h = on_usr1;
  CHECK(12, sys(N_action, 10, (long)&a, 0, 8) == 0 && sys(N_action, 12, (long)&b, 0, 8) == 0); self(10); self(12);
  r = sigsetjmp(A, 1);
  if (r == 0) { sys(N_mask, 2, (long)&none, 0, 8); return 13; }
  CHECK(14, r == 12 && ran == 5 && second == 2 && blocked() == both);
  CHECK(15, sys(N_mask, 2, (long)&none, 0, 8) == 0 && second == 2);
  self(10); CHECK(16, second == 3);
  return 0;
}

#elif PART == 5 || PART == 8 || PART == 9 || PART == 10
struct act { void (*h)(int, void *, u64 *);
#if defined(__x86_64__) || defined(__aarch64__)
  u64 fl; void (*re)(void); u64 mask; };
#define ACT(h, f) { h, 0x4000004 | (f), restorer, 0 }
#else
  u64 fl; u64 mask; };
#define ACT(h, f) { h, 4 | (f), 0 }
#endif
#if defined(__x86_64__)
enum { N_alt = 131 };
#else
enum { N_alt = 132 };
#endif
typedef struct { char *sp; int fl; u64 size; } stack_t;
#if PART == 8
/* the handlers' stack is an array of main's own frame, above the frames of the functions that run on both */
static jmp_buf *volatile to; static volatile int saves;
NI static void self(int s) { sys(N_kill, sys(N_pid, 0, 0, 0, 0), s, 0, 0); }
NI static int plain(long k, int deep) { /* the inner one, on the handlers' stack, leaves for the outer one */
  long m = opaque(k * 11); jmp_buf *b = deep ? &B : &A; int r = setjmp(*b);
  if (r == 0) { if (deep) longjmp(A, 4); self(10); return -1; }
  return m == k * 11 ? r : -2;
}
NI static int masked(long k, int deep) { /* the same by sigsetjmp, the mask saved */
  long m = opaque(k * 13); jmp_buf *b = deep ? &B : &A; int r = sigsetjmp(*b, 1);
  if (r == 0) { if (deep) longjmp(A, 5); self(10); return -1; }
  return m == k * 13 ? r : -2;
}
NI static int inner(long k) { /* a jump that stays on the handlers' stack */
  long m = opaque(k * 7); int r = setjmp(B); if (r == 0) longjmp(B, 6); return m == k * 7 ? r : -2;
}
static volatile int stayed;
NI static void handler(int s, void *i, u64 *uc) { stayed = inner(3); if (saves) masked(8, 1); else plain(8, 1); }
int main(void) {
  char alt[65536] __attribute__((aligned(16))); struct act a = ACT(handler, 0x8000000); stack_t s = { alt, 0, sizeof alt }; u64 none = 0;
  CHECK(1, sys(N_action, 10, (long)&a, 0, 8) == 0 && sys(N_alt, (long)&s, 0, 0, 0) == 0);
  CHECK(2, plain(5, 0) == 4); CHECK(3, stayed == 6);
  CHECK(4, sys(N_mask, 2, (long)&none, 0, 8) == 0);
  saves = 1; stayed = 0; CHECK(5, masked(5, 0) == 5); CHECK(6, stayed == 6);
  CHECK(7, masked(6, 0) == 5);
  return 0;
}
#elif PART == 9
/* the handlers' stack is in the frame of an activation of the very function whose landing a handler left behind there: that frame is gone */
static void handler(int s, void *i, u64 *uc);
NI static int both(int deep) {
  char *alt = __builtin_alloca(opaque(deep ? 16 : 65536));
  if (!deep) {
    struct act a = ACT(handler, 0x8000000); stack_t s = { alt, 0, 65536 };
    CHECK(1, sys(N_action, 10, (long)&a, 0, 8) == 0 && sys(N_alt, (long)&s, 0, 0, 0) == 0);
    sys(N_kill, sys(N_pid, 0, 0, 0, 0), 10, 0, 0); longjmp(A, 1);
  }
  if (setjmp(A) == 0) return 0;
  sys(N_exit, 3, 0, 0, 0); return 4;
}
NI static void handler(int s, void *i, u64 *uc) { both(1); }
int main(void) { return both(0); }
#elif PART == 10
/* one setjmp call filled two buffers in one activation, its stack pointer moved between them; the jump is by the older */
static char alt[65536] __attribute__((aligned(16)));
static void handler(int s, void *i, u64 *uc) {}
NI static int twice(jmp_buf *b) {
  volatile int n = 0;
  while (n < 2) {
    char *p = __builtin_alloca(opaque(64)); p[0] = (char)n; __asm__ volatile("" : : "r"(p) : "memory");
    int k = n; n = k + 1; if (setjmp(b[k])) return n;
  }
  n = 5; longjmp(b[0], 1);
}
int main(void) {
  struct act a = ACT(handler, 0x8000000); stack_t s = { alt, 0, sizeof alt };
  CHECK(1, sys(N_action, 10, (long)&a, 0, 8) == 0 && sys(N_alt, (long)&s, 0, 0, 0) == 0);
  static jmp_buf two[2]; int r = twice(two); return two[0]->r[6] == two[1]->r[6] && two[0]->r[12] == two[1]->r[12] && two[0]->r[13] == two[1]->r[13] ? 7 : r == 5 ? 0 : 8;
}
#else
static char alt[65536] __attribute__((aligned(16)));
static stack_t seen, held; static char *volatile where; static volatile long set, jumps;
static long altstack(stack_t *n, stack_t *o) { return sys(N_alt, (long)n, (long)o, 0, 0); }
static int in_alt(void) { return where >= alt && where < alt + sizeof alt; }
NI static void handler(int s, void *i, u64 *uc) {
  where = __builtin_frame_address(0); altstack(0, &seen); set = altstack(&seen, 0);
  held.sp = (char *)uc[2]; held.fl = (int)uc[3]; held.size = uc[4];
  if (jumps) longjmp(A, s);
}
NI static void self(int s) { sys(N_kill, sys(N_pid, 0, 0, 0, 0), s, 0, 0); }
NI static int leave(void) { int r = sigsetjmp(A, 1); if (r == 0) { self(10); return -1; } return r; }
int main(void) {
  struct act a = ACT(handler, 0x8000000), b = ACT(handler, 0); stack_t s = { alt, 0, sizeof alt }, o; char *first;
  CHECK(1, altstack(0, &o) == 0 && o.fl == 2 && o.sp == 0 && o.size == 0);
  s.size = 100; CHECK(2, altstack(&s, 0) == -12); s.size = sizeof alt;
  s.fl = 4; CHECK(3, altstack(&s, 0) == -22); s.fl = 0;
  CHECK(4, altstack(&s, 0) == 0 && altstack(0, &o) == 0 && o.sp == alt && o.fl == 0 && o.size == sizeof alt);
  CHECK(5, sys(N_action, 10, (long)&a, 0, 8) == 0 && sys(N_action, 12, (long)&b, 0, 8) == 0);
  self(10); first = where;
  CHECK(6, in_alt() && seen.fl == 1 && seen.sp == alt && set == -1);   /* on it: no other can be given */
  CHECK(7, held.fl == 0 && held.sp == alt && held.size == sizeof alt); /* the context's: the program was not on it */
  jumps = 1; CHECK(8, leave() == 10 && where == first);
  CHECK(9, altstack(0, &o) == 0 && o.fl == 0);                         /* left by a jump: not on it */
  CHECK(10, leave() == 10 && where == first);                          /* the next one begins at its top again */
  jumps = 0; self(12); CHECK(11, !in_alt() && seen.fl == 0 && set == 0);
  s.fl = 2; CHECK(12, altstack(&s, 0) == 0 && altstack(0, &o) == 0 && o.fl == 2);
  self(10); CHECK(13, !in_alt() && seen.fl == 2);
  return 0;
}

#endif
#elif PART == 6
/* two threads, each with its buffer, that let one another run between a setjmp and its jump */
enum { FLAGS = 0x350f00, TURNS = 40 };
int spawn(char *top, int *ptid, int *ctid);
#if defined(__x86_64__)
__asm__(".type spawn,@function\nspawn:\n movq %rdx, %r10\n movq %rsi, %rdx\n movq %rdi, %rsi\n movl $0x350f00, %edi\n xorl %r8d, %r8d\n movl $56, %eax\n syscall\n"
" testl %eax, %eax\n jz 1f\n ret\n1: xorl %ebp, %ebp\n call thread\n xorl %edi, %edi\n movl $60, %eax\n syscall\n ud2\n");
#elif defined(__aarch64__)
__asm__(".type spawn,%function\nspawn:\n mov x4, x2\n mov x2, x1\n mov x1, x0\n mov x0, #0x0f00\n movk x0, #0x35, lsl #16\n mov x3, #0\n mov x8, #220\n svc #0\n"
" cbz w0, 1f\n ret\n1: mov x29, #0\n bl thread\n mov x0, #0\n mov x8, #93\n svc #0\n brk #1\n");
#else
__asm__(".type spawn,%function\nspawn:\n mv a4, a2\n mv a2, a1\n mv a1, a0\n li a0, 0x350f00\n li a3, 0\n li a7, 220\n ecall\n beqz a0, 1f\n ret\n"
"1: call thread\n li a0, 0\n li a7, 93\n ecall\n unimp\n");
#endif
static char stack[65536] __attribute__((aligned(16))); static volatile int tid, sum[2];
NI static void deep(long *b, int n, int v) { volatile long t[3]; t[n % 3] = n; if (n == 0) { sys(N_yield, 0, 0, 0, 0); longjmp((void *)b, v); } deep(b, n - 1, v); sum[0] = -1; t[0]++; }
NI static int turns(long *b, int id) {
  volatile int n = 0; long m = opaque(id * 1000);
  int r = setjmp((void *)b);
  if (r) { if (r != n + 100 * id || m != id * 1000) return -1; sum[id]++; }
  if (++n <= TURNS) { sys(N_yield, 0, 0, 0, 0); deep(b, n % 5, n + 100 * id); }
  return 0;
}
__attribute__((used)) void thread(void) { if (turns((long *)B, 1)) sum[1] = -1000; }
int main(void) {
  tid = 1;
  if (spawn(stack + sizeof stack, (int *)&tid, (int *)&tid) < 0) return 1;
  CHECK(2, turns((long *)A, 0) == 0);
  while (tid) sys(N_yield, 0, 0, 0, 0);
  CHECK(3, sum[0] == TURNS); CHECK(4, sum[1] == TURNS);
  return 0;
}
#elif PART == 7
/* long double is the x87's: numbers on its stack in the program that has a landing in a function that has returned (sigsetjmp with the mask), and
   in the handler that leaves, taken off before it does */
static volatile long double one = 1, sum;
struct act { void (*h)(int); u64 fl; void (*r)(void); u64 mask; };
NI static void add_and_leave(int v) { long double x = one * 3; sum = sum + x; longjmp(A, v); }
int main(void) {
  struct act a = { add_and_leave, 0x4000000, restorer, 0 };
  CHECK(1, sys(N_action, 10, (long)&a, 0, 8) == 0);
  volatile int times = 0; int r = sigsetjmp(A, 1);
  sum = sum + one; times++;
  if (r == 0) { sys(N_kill, sys(N_pid, 0, 0, 0, 0), 10, 0, 0); return 5; }
  CHECK(2, r == 10); CHECK(3, times == 2);
  long double y = sum * 2 + one;
  CHECK(4, (int)y == 11);
  return 0;
}
#endif
