/* ci-run verdict: exit 0. pipe2(2) and pipe(2) into a buffer whose second descriptor's bytes are not mapped answer EFAULT
   and leave no descriptor open, as Linux frees both (do_pipe2's put_unused_fd); crt kept both open. A find of row 53's round.
   Checks itself (gcc's run on x86-64 to confirm). */
#define _GNU_SOURCE
#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
int main(void) {
  char *p = mmap(0, 8192, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  munmap(p + 4096, 4096);
  int lowest = dup(0); close(lowest);
  int *fds = (int *)(p + 4092);
  errno = 0;
  want("pipe2 across into the unmapped page", pipe2(fds, O_CLOEXEC), -1);
  want("its errno EFAULT", errno, EFAULT);
  errno = 0;
  want("pipe across into the unmapped page", pipe(fds), -1);
  want("its errno EFAULT", errno, EFAULT);
  int next = dup(0);
  want("the lowest free descriptor still the one before", next, lowest);
  close(next);
  int ok[2];
  want("pipe2 into a mapped buffer", pipe2(ok, 0), 0);
  want("its descriptors the lowest free", ok[0] == lowest && ok[1] == lowest + 1, 1);
  return bad;
}
