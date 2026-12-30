/* What the core's passes settle before a program runs (doc/core/SPEC.md §34), in an ordinary executable: a condition over a choice between constants, whose own
   condition is still asked and does what it does (fold); what a function's own bytes hold, until a store or a call may have written them, and what a loop
   leaves of a variable (forward); a truth asked for its truth, as it is or turned (truth). A ferry's day. native-exe-sample passes ferry.nodes, builds it and
   holds its output to ferry.out, gcc 15.2's (arm64) at -O0 and -O2; the controls choice-effect, frame-call and truth-turned each print another. Built without
   musl (CI_NO_MUSL=1 bin/ci nodes). */
long __syscall3 (long, long, long, long);
struct trip { int cars, lorries; long fare; };
static int bells;
static const int queue[6] = { 3, 14, 9, 0, 22, 7 };

static void say (const char *what, long v)
{
  char b[40];
  int k = 0, neg = v < 0;
  char d[20];
  int n = 0;
  while (*what) b[k++] = *what++;
  b[k++] = ' ';
  if (neg) b[k++] = '-', v = -v;
  do d[n++] = '0' + v % 10; while (v /= 10);
  while (n) b[k++] = d[--n];
  b[k++] = '\n';
  __syscall3 (1, 1, (long) b, k);
}

static int bell (int cars) { bells++; return cars > 10; }

/* both boats hold more than 30, so the answer is known; the bell is rung all the same */
static int fits (int cars) { if ((bell (cars) ? 36 : 48) > 30) return cars; return -1; }
/* one of them holds no more than 40, so it is asked */
static int large (int cars) { if ((cars > 10 ? 48 : 36) > 40) return 2; return 1; }

__attribute__ ((noinline)) static void board (struct trip *t, int cars) { t->cars += cars; t->fare += cars * 12L; }
static long crossing (int cars)
{
  struct trip t = { .cars = 2, .lorries = 5 };
  t.lorries = 1;
  long before = t.cars * 100 + t.lorries * 10 + t.fare;
  board (&t, cars);
  return before * 1000 + t.cars * 10 + t.lorries + t.fare;
}

/* the tide stays what it was in a loop that sets it again to the same, and not in one that sets another */
static int tide (int hours)
{
  int same = 4, turned = 4, sum = 0;
  for (int i = 0; i < hours; i++) { sum += same * 10 + turned; same = 4; if (i & 1) turned = 1; }
  return sum;
}

static int late (int now, int due) { return !(now <= due); }
static int even (int now, int due) { return !!(now == due) + ((now < due) == 0) * 2 + ((now > due) != 0) * 4; }

int main (void)
{
  long total = 0, taken = 0;
  for (int i = 0; i < 6; i++) { total = total * 3 + fits (queue[i]) + large (queue[i]); taken += crossing (queue[i]); }
  say ("cars", total);
  say ("bells", bells);
  say ("fares", taken);
  say ("tide", tide (5));
  int seen = 0;
  for (int now = 1; now < 4; now++) seen = seen * 100 + late (now, 2) * 10 + even (now, 2);
  say ("late", seen);
  return 0;
}
