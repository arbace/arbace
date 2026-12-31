/* Our own writing: thread-local objects, of this file and of the other, of every size and of alignments up to a cache line's twice, initialized and not; each thread has its own.
 * nobj-with: --hosted
 * nobj-regs: body
 * nobj-mutant: thread-other
 * nobj-mutant: thread-plain
 * nobj-mutant: thread-data
 * nobj-mutant: wide-half
 * nobj-section: .tdata WAT
 * nobj-section: .tbss WAT
 */
struct odd { char a; short b; char c[5]; };
int plain[3] = { 1, 2, 3 };
_Thread_local char c1 = 'x';
_Thread_local short s1 = -2;
_Thread_local int i1 = 40000, zero;
_Thread_local long l1 = -5000000000, lz;
_Thread_local double d1 = 0.1;
_Thread_local float f1 = 2.5f;
_Thread_local long double x1 = 1.25L;
_Thread_local __int128 w1 = (__int128) 7 << 70;
_Thread_local struct odd o1 = { 'q', 300, "four" };
_Thread_local int *to = &plain[1];
_Thread_local const int fixed = 77;
_Thread_local _Alignas(64) char line[70] = "a line of its own";
_Thread_local _Alignas(128) long far;
_Thread_local long many[100];
/* (values of 16 bytes and conversions to them, in an initializer) */
long double tenth = 0.1L, less = -3, most = 18446744073709551615ul, minus = -0.0, half = 1.5f; __int128 wide = -5, wider = -(__int128) 9 << 90; double cut = -0.1L;
static __thread unsigned char own = 200;
static __thread struct { long n; char *at; } state;
extern __thread int theirs;
extern _Thread_local long their[4];
extern __thread short near_one __attribute__((visibility("hidden"), tls_model("local-exec")));

int *where(int k) { switch (k) { case 0: return &i1; case 1: return &zero; case 2: return &theirs; default: return (int *) &many[k]; } }
/* an address is asked once here, and used on both sides of a call */
long step(long by) {
  static _Thread_local long calls = 10; static _Thread_local int empty;
  int *p = where(0); *p += (int) by; i1 += 1; many[by & 63] += i1; own++; empty += 2;
  state.n += own; state.at = &line[by & 7]; theirs -= 3; their[by & 3] ^= calls; near_one += 5; s1 *= 3; c1 ^= 1; far += *state.at;
  d1 += f1; f1 *= 1.5f; x1 += d1; w1 += by; o1.b += o1.a; o1.c[by & 3]++; lz = l1 / 3; l1 -= lz; *to += 1;
  if (++calls == 13) to = &plain[2];
  return calls * 100 + empty;
}
long sum(void) {
  long n = 0;
  for (int i = 0; i < 100; i++) n = n * 3 + many[i];
  for (int i = 0; i < 70; i++) n = n * 5 + line[i];
  for (int i = 0; i < 4; i++) n = n * 7 + their[i];
  return n + state.n + far + zero + fixed + own + near_one + theirs;
}
double floats(void) { return d1 * 3 + f1 + (double) x1; }
long rest(void) { return (long) (w1 >> 64) + (long) w1 + o1.b + o1.c[1] + s1 + c1 + lz + l1 + *to; }
int aligned(void) { return !((unsigned long) line & 63) && !((unsigned long) &far & 127) && !((unsigned long) &x1 & 15) && !((unsigned long) &w1 & 15) && !((unsigned long) their & 7); }
int apart(void *a) { return a != (void *) &i1 && (char *) &c1 != (char *) &i1; }
