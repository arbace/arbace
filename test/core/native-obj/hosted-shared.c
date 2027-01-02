/* Our own writing: a file of a shared library. What the program defines too is the program's, for the library as well; what the library keeps for itself is its own; its threads' objects
 * are found by the loader's __tls_get_addr, with values kept around that call.
 * nobj-with: --hosted
 * nobj-opts: -fPIC
 * nobj-library: yes
 * nobj-regs: body
 * nobj-mutant: far-near
 * nobj-mutant: far-inner
 * nobj-mutant: thread-other
 * nobj-mutant: thread-base
 * nobj-mutant: thread-data
 * nobj-mutant: table-ro
 */
#define OWN __attribute__((visibility("hidden")))
#define GUARDED __attribute__((visibility("protected")))
int common = 1, mine = 2; OWN int shut = 3; GUARDED int fixed = 4; static int inside = 5; const int five = 5;
extern int programs, nobodys __attribute__((weak));
int asked(void) { return 10; }
OWN int asked_inside(void) { return 20; }
GUARDED int asked_here(void) { return 30; }
static int asked_static(void) { return 40; }
extern int of_program(int);
extern void nobody(void) __attribute__((weak));
int all(void) { return asked() + asked_inside() + asked_here() + asked_static(); }
int (*which(int k))(void) { switch (k) { case 0: return asked; case 1: return asked_inside; case 2: return asked_here; default: return asked_static; } }
int (*const table[])(void) = { asked, asked_inside, asked_here, asked_static };
int by_table(int k) { return table[k](); }
int *place(int k) { switch (k) { case 0: return &common; case 1: return &mine; case 2: return &shut; case 3: return &fixed; case 4: return &inside; case 5: return &programs; default: return &nobodys; } }
int sum(void) { common += 1; mine += 1; shut += 1; fixed += 1; inside += 1; programs += 1; return common + 10 * mine + 100 * shut + 1000 * fixed + 10000 * inside + 100000 * programs + five + (nobody ? 1 : 0); }
int (*taken(void))(int) { return of_program; }

__thread int each = 7; __thread long many[20]; static __thread int apart = 8, still = 9; OWN __thread char word[] = "own"; extern __thread int theirs;
__thread int quick __attribute__((tls_model("initial-exec"))) = 11;
int *thread_place(int k) { switch (k) { case 0: return &each; case 1: return &apart; case 2: return (int *) word; case 3: return &theirs; case 4: return &quick; default: return (int *) &many[k]; } }
/* values that live across the calls: whole numbers in registers, floating ones, the arguments */
long around(long a, long b, long c, long d, long e, long f, double x) {
  double y = x * 1.5; long g = a ^ b, h = c - d, i = e * f;
  each += (int) a; apart += (int) b; many[c & 15] += d; word[0] ^= 1; theirs += (int) e; quick += (int) f; still++;
  for (int k = 0; k < 4; k++) { many[k] += each + (long) y; g += many[k] * h; y += apart; }
  return g + 3 * h + 5 * i + (long) (y * 4) + a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * f + still + word[0] + theirs + quick;
}
int *counter(void) { static __thread int n = 100; n++; return &n; }

int began; extern int log_of(int);
__attribute__((constructor)) static void begin(void) { began = common + 1000; }
__attribute__((destructor)) static void end(void) { log_of(began); }
