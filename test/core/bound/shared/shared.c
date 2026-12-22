/* The C side of the shared places' litmus programs (doc/core/SPEC.md §20.7.1), its other side shared.go: C runs on the flat dialect's
   evaluator, the Go side's goroutine at the same time. Each test is a function of n rounds: the two sides meet (ready, start), run the
   test's body at once, C hands over what it read (r1, r2, done). A suffix is the order C asks for: rlx, ar (acquire and release), sc.
   test/core/bound/shared/shared.core declares the places. */
#define RLX __ATOMIC_RELAXED
#define ACQ __ATOMIC_ACQUIRE
#define REL __ATOMIC_RELEASE
#define SC __ATOMIC_SEQ_CST

/* each on a cache line of its own: on one line, a store and the next load of the other place go together, and hide a reordering */
#define PLACE _Alignas(64)
PLACE _Atomic int ready;
PLACE _Atomic int start;
PLACE _Atomic int done;
PLACE _Atomic int r1;
PLACE _Atomic int r2;
PLACE _Atomic int x;
PLACE _Atomic int y;
PLACE _Atomic int inside;
PLACE _Atomic int turn;
PLACE _Atomic long sum;
PLACE int d;                  /* plain, declared :race */
PLACE volatile int v;         /* volatile, declared :race: C gives it no order between threads */
PLACE unsigned __int128 wide; /* wider than a word, declared :race */

extern void shared_wait(_Atomic int *p, int old);
extern void shared_wake(_Atomic int *p);

#define ROUNDS for (int r = 4; r < n + 4; r++) /* from 4: a value of a round, and of the one before, is told from 0, 1 and 2 */
#define MEET do { ready = r; while (start != r) ; } while (0)
#define GIVE(a, b) do { r1 = (a); r2 = (b); done = r; } while (0)

/* store buffering: x = 1; read y, against y = 1; read x */
#define SB(name, st, ld) void name(int n) { ROUNDS { MEET; __atomic_store_n(&x, 1, st); int a = __atomic_load_n(&y, ld); GIVE(a, 0); } }
SB(sb_rlx, RLX, RLX)
SB(sb_ar, REL, ACQ)
SB(sb_sc, SC, SC)

/* message passing, C the writer: d = r; x = r, and C the reader */
#define MPW(name, st) void name(int n) { ROUNDS { MEET; d = r; __atomic_store_n(&x, r, st); GIVE(0, 0); } }
#define MPR(name, ld) void name(int n) { ROUNDS { MEET; int a = __atomic_load_n(&x, ld); int b = d; GIVE(a, b); } }
MPW(mpw_rlx, RLX)
MPW(mpw_ar, REL)
MPR(mpr_rlx, RLX)
MPR(mpr_ar, ACQ)

/* load buffering: read y; x = 1, against read x; y = 1 */
#define LB(name, st, ld) void name(int n) { ROUNDS { MEET; int a = __atomic_load_n(&y, ld); __atomic_store_n(&x, 1, st); GIVE(a, 0); } }
LB(lb_rlx, RLX, RLX)
LB(lb_ar, REL, ACQ)

/* coherence of two reads of one place, C the writer and C the reader */
void cow_rlx(int n) { ROUNDS { MEET; __atomic_store_n(&x, 1, RLX); __atomic_store_n(&x, 2, RLX); GIVE(0, 0); } }
void cor_rlx(int n) { ROUNDS { MEET; int a = __atomic_load_n(&x, RLX); int b = __atomic_load_n(&x, RLX); GIVE(a, b); } }

/* read-modify-writes from both sides, begun together; Go goes on until C has done its n */
#define ADD(name, body) void name(int n) { int r = 4; MEET; for (int i = 0; i < n; i++) body GIVE(0, 0); }
ADD(add_rlx, __atomic_fetch_add(&sum, 3, RLX);)
ADD(add_sc, sum += 3;)
ADD(add_cas, {
  long old = __atomic_load_n(&sum, RLX);
  while (!__atomic_compare_exchange_n(&sum, &old, old + 3, 0, SC, RLX))
    ;
})

/* a wait on a value: turn is C's when odd */
void pingpong(int n)
{
  for (int i = 0; i < n; i++) {
    int t = turn;
    while (!(t & 1)) { shared_wait(&turn, t); t = turn; }
    turn = t + 1;
    shared_wake(&turn);
  }
}

/* both sides inside at once: inside counts an entry by 1 and an exit by 16; the rounds in which C came while Go was inside */
int together(int n)
{
  int both = 0;
  ROUNDS {
    MEET;
    if (__atomic_fetch_add(&inside, 1, SC) == 1) both++;
    for (int i = 0; i < 4; i++) (void) __atomic_load_n(&x, RLX);
    __atomic_fetch_add(&inside, 16, SC);
    GIVE(0, 0);
  }
  return both;
}

/* races, two writes a round, so that a read may come between: of one word, every value read is one some write wrote; of two
   words, each half is, and the two may be of two writes. The value's halves repeat it (unsigned: no overflow) */
#define WORD(k) (int) ((unsigned) (k) * 0x10001u)
#define WIDE(k) ((unsigned __int128) (unsigned) (k) << 64 | (unsigned) (k))
#define PAUSE for (int i = 0; i < 2; i++) (void) __atomic_load_n(&x, RLX)
void word(int n) { ROUNDS { MEET; v = WORD(2 * r); PAUSE; v = WORD(2 * r + 1); GIVE(0, 0); } }
void words(int n) { ROUNDS { MEET; wide = WIDE(2 * r); PAUSE; wide = WIDE(2 * r + 1); GIVE(0, 0); } }

int main(void) { return 0; }
