/* ci-run verdict: exit 0. readv(2) of a pipe holding 4 bytes into two mapped iovecs of 4: Linux answers the 4 bytes at once
   (pipe_read returns what the pipe holds), it does not wait for more for the second iovec. The c-left-rows round 3 re-check's
   MEDIUM (rvclr3-readv-pipe.c, pre-existing since 709608ed66): crt read each iovec in turn, and the second's read waited
   forever on the empty pipe. Checks itself (gcc's run on x86-64 to confirm). */
#include <stdio.h>
#include <sys/uio.h>
#include <unistd.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
int main(void) {
  int pf[2]; pipe(pf); write(pf[1], "abcd", 4);
  char a[4], b[4];
  struct iovec v[2] = {{a, 4}, {b, 4}};
  want("readv of a pipe holding 4 bytes, two iovecs of 4", readv(pf[0], v, 2), 4);
  want("the first byte", a[0], 'a');
  return bad;
}
