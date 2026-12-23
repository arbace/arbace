/* ci-run verdict: exit 0. A read from a pipe into a buffer with no writable byte answers -1 EFAULT and leaves the pipe's bytes
   where they were, as Linux's pipe_read does when its copy fails before it read a byte: the next read, of 4096, takes all 4096
   written. crt kept the 16 bytes the refused read had asked for, and the next read returned those 16 alone (emu-protect-1223's
   reading, mprotect-exec.c). Checks itself. */
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static char out[4096], in[4096];
int main(void) {
  int p[2], i;
  char *none = mmap(0, 4096, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  for (i = 0; i < 4096; i++) out[i] = (char)(i * 7 + 1);
  if (none == MAP_FAILED || pipe(p)) { puts("setup"); return 2; }
  want("write 4096", write(p[1], out, 4096), 4096);
  want("read 16 into PROT_NONE: -1", read(p[0], none, 16), -1);
  want("  EFAULT", errno, EFAULT);
  want("read 4096 after", read(p[0], in, 4096), 4096);
  want("  the bytes written", memcmp(in, out, 4096) == 0, 1);
  return bad;
}
