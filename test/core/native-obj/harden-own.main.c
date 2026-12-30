/* Our own writing. */
#include <stdio.h>
#include <stdlib.h>
struct bag { long street; char letters[24]; };
long round_of(struct bag *, long), folded(long), walk(long);
long weigh(const void *bag, long n) { long s = 1; for (long i = 0; i < n; i++) s = s * 5 + ((const unsigned char *) bag)[i]; return s; }
#ifdef __aarch64__
static unsigned long task[4] = { 1, 2, 0x5566778899aabb00, 4 };
#define WORD task[2]
static void begin(void) { __asm__ volatile("msr tpidr_el0, %0" : : "r"(task)); }
void __stack_chk_fail(void) { printf("noticed\n"); exit(0); }
#else
#include <signal.h>
#include <unistd.h>
/* (a program's own gs begins at 0: the name's place is the word's) */
unsigned long desk_word = 0x5566778899aabb00;
#define WORD desk_word
static void fault(int s) { write(1, "noticed\n", 8); _exit(0); }
static void begin(void) { signal(SIGSEGV, fault); signal(SIGILL, fault); signal(SIGABRT, fault); }
#endif
void turn(void) { WORD ^= 0x1234567800; }
int main(void) {
  struct bag b = { 12, "letters for the lane" }; begin();
  for (long n = 0; n <= 24; n += 8) printf("%ld %ld %ld\n", round_of(&b, n), folded(n * 5 + 3), walk(n));
  WORD += 256; printf("%ld\n", round_of(&b, 24));
#ifndef __aarch64__
  fflush(stdout);
#endif
  round_of(&b, 40); printf("nothing noticed\n");
  return 0;
}
