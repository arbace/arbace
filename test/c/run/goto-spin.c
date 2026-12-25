/* ci-run verdict: exit 0. Loops made of gotos, and one closed by longjmp, with no other call in them, that wait for a flag which SIGALRM's handler or another thread sets:
   only a structured loop's turns counted against ci's preemption budget, so each of these never ended, on the interpreter and in cf2g's Go
   (llvm-loop-switch-1225, which found the same in LLVM IR's branches between blocks). Checks itself (gcc's run on x86-64 to confirm). */
#include <pthread.h>
#include <setjmp.h>
#include <signal.h>
#include <stdio.h>
#include <sys/time.h>
#include <unistd.h>
static volatile int flag;
static void tick(int s) { (void)s; flag = 1; }
static void *setter(void *a) { (void)a; usleep(2000); __atomic_store_n(&flag, 1, __ATOMIC_RELEASE); return 0; }

static int plain(void) {
again:
  if (!flag) goto again;
  return flag;
}
static int two(void) { /* a loop of two parts, an inner one in it */
  long n = 0;
  int j;
head:
  j = 0;
in:
  if (++j < 3) goto in;
  if (flag) goto out;
  n++;
  goto head;
out:
  return flag + (n < 0);
}
static int arms(int x) { /* to and fro between an if's two branches */
  if (x) {
  a:
    if (!flag) goto b;
  } else {
  b:
    if (!flag) goto a;
  }
  return flag;
}
static int body(void) { /* the label within a loop's body, the loop itself turning once */
  int k = 0;
  do
    if (k == 0) {
    l:
      if (!flag) goto l;
    }
  while (++k < 1);
  return flag;
}
static int cases(void) { /* a switch left by a goto to before it, and a label among its cases */
top:
  switch (flag) {
  case 0:
    goto top;
  case 1:
  c:
    if (!flag) goto c;
  }
  return flag;
}
static int computed(void) {
  static void *const to[] = { &&spin, &&done };
spin:
  goto *to[flag];
done:
  return flag;
}
static jmp_buf back;
static int jumped(void) {
  setjmp(back);
  if (!flag) longjmp(back, 1);
  return flag;
}
static int bad;
static void show(const char *how, int k, int v) {
  printf("%s %d: %d\n", how, k, v);
  if (v != 1) bad = 1;
}
static int run(int k) {
  switch (k) {
  case 0: return plain();
  case 1: return two();
  case 2: return arms(1);
  case 3: return body();
  case 4: return cases();
  case 5: return computed();
  default: return jumped();
  }
}
int main(int argc, char **argv) { /* an argument, 0 to 6: that loop alone */
  int one = argc > 1 ? argv[1][0] - '0' : -1;
  struct itimerval t = { { 0, 0 }, { 0, 2000 } };
  signal(SIGALRM, tick);
  for (int k = 0; k < 7; k++) {
    if (one >= 0 && k != one) continue;
    flag = 0;
    setitimer(ITIMER_REAL, &t, 0);
    show("handler", k, run(k));
  }
  for (int k = 0; k < 7; k++) {
    if (one >= 0 && k != one) continue;
    pthread_t h;
    flag = 0;
    pthread_create(&h, 0, setter, 0);
    int v = run(k);
    pthread_join(h, 0);
    show("thread", k, v);
  }
  return bad;
}
