/* object-asm-goto-out.c's hosted harness (core-kernel c2r-objects-judge). Arbace's own, EPL-1.0. */
#define _GNU_SOURCE
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <ucontext.h>
struct row { int bytes, on, from; };
extern struct row __start_goto_rows[], __stop_goto_rows[];
int first_of(const int *), shared_out(unsigned, const unsigned *, unsigned *), replace(int *, int, int), order(int, int, unsigned char *, unsigned short *), exchanged(int, long *), search(const int *, int);

static void divided(int sig, siginfo_t *i, void *c) {
  greg_t *rip = &((ucontext_t *)c)->uc_mcontext.gregs[REG_RIP];
  for (struct row *r = __start_goto_rows; r != __stop_goto_rows; r++) {
    long into = *rip - (greg_t)((char *)&r->from + r->from);
    if (into >= 0 && into < r->bytes) { *rip = (greg_t)((char *)&r->on + r->on); return; }
  }
  _Exit(3);
}

int main(void) {
  struct sigaction a = { .sa_sigaction = divided, .sa_flags = SA_SIGINFO };
  int x = 5, y = -5, at = 9, list[] = { 1, 2, 30, 7, 4 }, more[] = { 1, 2, 30 };
  unsigned char low = 0;
  unsigned short word = 0;
  long keep = 3, held;
  unsigned heads = 5, left;
  int r;
  sigaction(SIGFPE, &a, 0);
  printf("%d %d\n", first_of(&x), first_of(&y));
  r = shared_out(47, &heads, &left);
  printf("%d, left %u", r, left);
  heads = 0;
  r = shared_out(47, &heads, &left);
  printf(" %d, left %u\n", r, left);
  printf("%d", replace(&at, 9, 12));
  printf(" %d %d\n", replace(&at, 9, 13), at);
  printf("%d", order(1, 2, &low, &word));
  printf(" %d", order(300, 2, &low, &word));
  printf(" %d %d %d\n", order(70000, 70000, &low, &word), low, word);
  printf("%d", exchanged(8, &keep));
  printf(" %d %ld\n", exchanged(4, &keep), keep);
  /* rbx as the caller left it */
  asm("movq $77, %%rbx; call exchanged; movq %%rbx, %0" : "=&r" (held), "=a" (r) : "D" (4), "S" (&keep)
      : "rbx", "rcx", "rdx", "r8", "r9", "r10", "r11", "memory", "cc");
  printf("rbx: %ld %d\n", held, r);
  printf("%d %d\n", search(list, 5), search(more, 3));
  return 0;
}
