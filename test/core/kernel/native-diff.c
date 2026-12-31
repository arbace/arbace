/* The driver of the random C programs (arbace.kernel.nativediff; doc/core/SPEC.md): each of the table's programs in a process of its own, on
   six pairs of arguments, one line each: SEED, the sum of all it handed to chk and returned, how often it called chk. With a seed as its
   argument, that program alone, every value a line. One that does not end is stopped after three seconds of the processor's (signal 27), not of the
   clock's: the host may be busy. */
#ifdef NOWHERE
/* What a program names where no run comes to it, for the reference that keeps the names. */
int nowhere (int x) { return x; }
void never_run (void) { }
#else
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/wait.h>
#include <unistd.h>

typedef unsigned long u64;
extern const struct { long seed; u64 (*f) (u64, u64); } progs[];
static u64 sum = 1, calls;
static int said;

void chk (u64 v) { sum = (sum ^ v) * 0x100000001b3ul; sum ^= sum >> 31; calls++; if (said) { printf ("%lu: %lx\n", calls, v); fflush (stdout); } }
void chk2 (unsigned __int128 v) { chk ((u64) (v >> 64)); chk ((u64) v); }

static const u64 with[][2] = { { 0, 0 }, { 1, ~0ul }, { 0x80000000ul, 7 }, { 0x7fffffffffffffff, 0x8000000000000000 }, { 0x0123456789abcdef, 0xfedcba9876543210 }, { 40, 3 } };

static void run (u64 (*f) (u64, u64)) {
  for (unsigned i = 0; i < sizeof with / sizeof *with; i++) { u64 r = f (with[i][0], with[i][1]); if (said) printf ("returned %lx\n", r); chk (r); }
}

int main (int argc, char **argv) {
  long only = argc > 1 ? atol (argv[1]) : -1;
  for (int i = 0; progs[i].f; i++) {
    if (argc > 1 && progs[i].seed != only) continue;
    fflush (stdout);
    pid_t p = fork ();
    if (p == 0) { said = argc > 1; setitimer (ITIMER_PROF, &(struct itimerval) { .it_value.tv_sec = 3 }, 0); run (progs[i].f); printf ("%ld %016lx %lu\n", progs[i].seed, sum, calls); fflush (stdout); _exit (0); }
    int st = 0;
    if (p < 0 || waitpid (p, &st, 0) < 0) return 2;
    if (st) printf ("%ld status %d signal %d\n", progs[i].seed, WEXITSTATUS (st), WTERMSIG (st));
  }
  puts ("end");
  return 0;
}
#endif
