/* ci-run verdict: exit 0. A break lowered and raised again: whole pages above the lower one are new, zeros, and none till
   then (EFAULT); what is left of the page it stands in keeps its bytes. Linux 7.3.9 so; before c-silent-2-1223 ci kept the pages and their bytes. Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/syscall.h>
#include <unistd.h>

#define P 4096
static char *brk_to(char *a) { return (char *)syscall(SYS_brk, a); }

int main(void) {
  char *at = brk_to(0), *b = (char *)(((unsigned long)at + P - 1) & -(unsigned long)P);
  if (brk_to(b + 4 * P) != b + 4 * P) return 1;
  memset(b, 'x', 4 * P);
  /* into the second page: the third and the fourth go */
  if (brk_to(b + P + 100) != b + P + 100) return 2;
  int p[2];
  if (pipe(p) || write(p[1], b + 2 * P - 1, 1) != 1) return 13;
  if (write(p[1], b + 2 * P, 1) != -1 || errno != EFAULT) return 14;
  if (brk_to(b + 4 * P) != b + 4 * P) return 3;
  if (b[0] != 'x' || b[P + 99] != 'x') return printf("the bytes below the break: %d %d\n", b[0], b[P + 99]), 4;
  if (b[P + 100] != 'x' || b[2 * P - 1] != 'x') return printf("the rest of its page: %d %d\n", b[P + 100], b[2 * P - 1]), 5;
  for (long i = 2 * P; i < 4 * P; i++)
    if (b[i]) return printf("byte %ld of the new pages: %d\n", i, b[i]), 6;
  /* to a page's start, raised by some bytes, then by pages */
  memset(b, 'y', 4 * P);
  if (brk_to(b + P) != b + P || brk_to(b + P + 10) != b + P + 10) return 7;
  if (b[P] || b[P + 9]) return printf("the first new bytes: %d %d\n", b[P], b[P + 9]), 8;
  if (brk_to(b + 3 * P) != b + 3 * P || b[P - 1] != 'y') return 9;
  for (long i = P; i < 3 * P; i++)
    if (b[i]) return printf("byte %ld of the new pages: %d\n", i, b[i]), 10;
  /* the first page's: a raise that the old one's last page holds shows what it had */
  memset(b, 'z', 3 * P);
  if (brk_to(b + 2 * P + 5) != b + 2 * P + 5 || brk_to(b + 2 * P + 50) != b + 2 * P + 50) return 11;
  if (b[2 * P + 49] != 'z') return printf("the page that stayed: %d\n", b[2 * P + 49]), 12;
  return 0;
}
