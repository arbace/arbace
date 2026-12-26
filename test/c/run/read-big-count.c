/* ci-run verdict: exit 0. read(2) with a 64 MiB count on a pipe holding one byte, 300 times: each read answers 1, and the
   process's peak memory grows by far less than the count (getrusage's ru_maxrss, under 256 MiB). The c-left-rows re-check's
   MEDIUM 1 (rvclr2-bigread.c): crt's read made a buffer of the count asked before each read, 1.29 GB of peak memory on ci;
   it reads into the program's own bytes when one mapping holds them. Checks itself (gcc's run on x86-64 to confirm). */
#include <stdio.h>
#include <unistd.h>
#include <sys/resource.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static char buf[64 << 20];
int main(void) {
  int fd[2]; struct rusage r0; getrusage(RUSAGE_SELF, &r0);
  want("pipe", pipe(fd), 0);
  long tot = 0;
  for (int i = 0; i < 300; i++) { write(fd[1], "x", 1); tot += read(fd[0], buf, sizeof buf); }
  want("bytes read, one a read", tot, 300);
  want("the byte read", buf[0], 'x');
  struct rusage ru;
  want("getrusage", getrusage(RUSAGE_SELF, &ru), 0);
  want("peak memory under 256 MiB", ru.ru_maxrss - r0.ru_maxrss < 256 * 1024, 1); /* over what the runner had at the start */
  return bad;
}
