/* The harness of object-asm-section.c: it catches the traps and the failed read by the unit's own tables, writes the second versions and another
   toll over the first, and prints what it saw. Arbace's own, EPL-1.0. */
#define _GNU_SOURCE
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <ucontext.h>
#include <unistd.h>

struct mishap { unsigned short grade, line; int says, house, at; };
struct rescue { int note, at, on; };
struct other_way { int here, there; unsigned char here_long, there_long; unsigned short why; };
extern struct mishap __start_mishaps[], __stop_mishaps[];
extern struct rescue __start_rescues[], __stop_rescues[];
extern struct other_way __start_other_ways[], __stop_other_ways[];
struct toll { int bridge, at; };
extern struct toll __start_tolls[], __stop_tolls[];
extern int __start_by_scales[], __stop_by_scales[];

int crossed(int *), doorway(int), fetch(const int *, int *), pick(int), weighed(int), noted(int), seat(void), noted_by_choice(int), chosen_operands(int);
const struct mishap *listed(void);
void stamp(int *);
void step_to(int *p, int by) { *p += by; }

/* what a field that holds a distance from itself points to */
#define AT(field) ((void *)((char *)&(field) + (field)))

/* the unit's list of registers */
static const int seats[16] = { REG_RAX, REG_RBX, REG_RCX, REG_RDX, REG_RSI, REG_RDI, REG_RBP, REG_RSP, REG_R8, REG_R9, REG_R10, REG_R11, REG_R12, REG_R13, REG_R14, REG_R15 };

static void trapped(int sig, siginfo_t *info, void *context) {
  greg_t *regs = ((ucontext_t *)context)->uc_mcontext.gregs;
  for (struct mishap *m = __start_mishaps; m < __stop_mishaps; m++)
    if (m->at && AT(m->at) == (void *)regs[REG_RIP]) {
      printf("line %d, grade %d: %s (%s)\n", m->line, m->grade, (char *)AT(m->says), (char *)AT(m->house));
      regs[REG_RIP] += 2;
      return;
    }
  _exit(71);
}

static void failed(int sig, siginfo_t *info, void *context) {
  greg_t *regs = ((ucontext_t *)context)->uc_mcontext.gregs;
  for (struct rescue *r = __start_rescues; r < __stop_rescues; r++)
    if (AT(r->at) == (void *)regs[REG_RIP]) {
      regs[seats[r->note % 16]] = r->note / 16;
      regs[REG_RIP] = (greg_t)AT(r->on);
      return;
    }
  _exit(72);
}

static void write_over(void *place, const void *with, size_t n) {
  unsigned long page = (unsigned long)place & -4096UL;
  if (mprotect((void *)page, 8192, PROT_READ | PROT_WRITE | PROT_EXEC)) _exit(73);
  memcpy(place, with, n);
}

static void both_ways(const char *when) {
  int paper = 5;
  stamp(&paper);
  printf("%s: pick %d, paper %d\n", when, pick(6), paper);
}

int main(void) {
  struct sigaction ill = { .sa_sigaction = trapped, .sa_flags = SA_SIGINFO }, segv = { .sa_sigaction = failed, .sa_flags = SA_SIGINFO };
  sigaction(SIGILL, &ill, 0);
  sigaction(SIGSEGV, &segv, 0);

  printf("%d\n", doorway(20));
  printf("%d\n", doorway(-4));
  printf("%d\n", doorway(1000));

  const struct mishap *m = listed();
  printf("%s, line %d, grade %d, %d, in the table %d\n", (char *)AT(m->says), m->line, m->grade, *(int *)AT(m->house), m >= __start_mishaps && m < __stop_mishaps);

  int good = 1234, to = -1, r = fetch(&good, &to);
  printf("read: %d, %d\n", r, to);
  to = -1, r = fetch((const int *)16, &to);
  printf("not read: %d, %d\n", r, to);

  both_ways("first");
  for (struct other_way *o = __start_other_ways; o < __stop_other_ways; o++) {
    unsigned char way[256];
    if (o->there_long > o->here_long) { printf("%d: %d bytes do not fit into %d\n", o->why, o->there_long, o->here_long); return 1; }
    memset(way, 0x90, sizeof way);
    memcpy(way, AT(o->there), o->there_long);
    write_over(AT(o->here), way, o->here_long);
    printf("written over, for %d\n", o->why);
  }
  both_ways("second");

  int purse = 0x05060708, dearer = 7;
  printf("%x\n", crossed(&purse));
  for (struct toll *t = __start_tolls; t < __stop_tolls; t++) {
    int was;
    char *toll = (char *)t + t->at;
    memcpy(&was, toll, sizeof was);
    write_over(toll, &dearer, sizeof dearer);
    printf("bridge %d took %x\n", t->bridge, was);
  }
  crossed(&purse);
  printf("%x\n", crossed(&purse));

  printf("%d\n", weighed(14));
  for (int *b = __start_by_scales; b < __stop_by_scales; b++) { unsigned char *i = AT(*b); printf("a call by %02x %02x\n", i[0], i[1]); }

  printf("%d %d %d\n", noted(1), noted(-1), noted(-2));
  printf("%d %d %d %d\n", seat(), noted_by_choice(1), noted_by_choice(-1), chosen_operands(2));
  return 0;
}
