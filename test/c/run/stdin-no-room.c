/* ci-run verdict: exit 0. read(2) of standard input redirected from a regular file holding "ABCDEFGH" (test/c/run/
   stdin-no-room.stdin, bin/ci check's and selfcheck-controls' input for this row) into a buffer with no writable byte: -1
   EFAULT, then the next read gives "ABCD" (the byte read to tell end of file from bytes given back). crt gave that byte back
   only on a host file, not on a standard stream: the next read gave "BCDE" (the review of b0cac56b92, F1; gcc 15.2 on x86-64
   gives each line). A standard input at its end (an empty file, /dev/null) runs no line. Checks itself. */
#define _GNU_SOURCE
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
int main(void) {
  char b[8] = {0};
  void *u = mmap(0, 4096, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  munmap(u, 4096);
  errno = 0;
  long r = read(0, u, 4);
  if (r == 0) {
    printf("standard input at its end: no line run\n");
    return 0;
  }
  want("read into no room: -1 EFAULT", r == -1 && errno == EFAULT, 1);
  want("the next read", read(0, b, 4), 4);
  want("its bytes \"ABCD\"", strcmp(b, "ABCD"), 0);
  return bad;
}
