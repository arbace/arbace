/* ci-run verdict: exit 0. A system call's buffer that runs into an unmapped page (the c-left-rows review's row 21, point 4):
   Linux moves what is mapped and answers the short count, EFAULT when not one byte is, and never raises SIGSEGV; ci raised it
   to the program's handler (crt's W faulted). read(2) and readv(2) of /dev/zero into a buffer whose last 8 bytes lie past the
   mapping's end answer 8 (read_iter_zero's short count); read(2) and write(2) of a buffer whose first byte is not mapped
   answer EFAULT, and so does uname(2) into an unmapped buffer; readv(2) of /dev/zero whose second iovec is not mapped answers
   the first's 4 bytes, errno untouched (the c-left-rows re-check's rvclr2-readv.c), and readv(2) of a pipe holding two chunks
   of 4096 (two writes of a page each) answers the first chunk, 4096, the second left in the pipe: Linux's pipe copies a chunk
   whole or not at all, and merges a small write into the last chunk, so one chunk of 16, or two writes of 4, across both
   iovecs are EFAULT on Linux (gcc 15.2 on Linux 7.3.9), crt's named limit (SPEC §12.1), and no line here. Checks itself (gcc's
   run on x86-64 to confirm). */
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <signal.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>
#include <sys/uio.h>
#include <sys/utsname.h>
static int bad;
static void want(const char *what, long long got, long long exp) {
  if (got != exp) { printf("BAD %s: %lld, want %lld\n", what, got, exp); bad = 1; } else printf("%s: %lld\n", what, got);
}
static volatile int hits;
static void h(int s) { (void)s; hits++; }
int main(void) {
  signal(SIGSEGV, h);
  char *p = mmap(0, 8192, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  munmap(p + 4096, 4096);
  int z = open("/dev/zero", O_RDONLY);
  want("/dev/zero opened", z >= 0, 1);
  memset(p + 4080, 7, 16);
  want("read across into the unmapped page: the short count", read(z, p + 4088, 16), 8);
  want("its bytes read", p[4088] == 0 && p[4095] == 0 && p[4087] == 7, 1);
  memset(p + 4080, 7, 16);
  char q[4] = {7, 7, 7, 7};
  struct iovec iov[2] = {{q, 4}, {p + 4092, 8}};
  want("readv across into the unmapped page: the short count", readv(z, iov, 2), 8);
  want("its bytes read", q[0] == 0 && p[4095] == 0 && p[4091] == 7, 1);
  errno = 0;
  want("read into an unmapped buffer", read(z, p + 4096, 8), -1);
  want("its errno", errno, EFAULT);
  int fd[2]; pipe(fd);
  errno = 0;
  want("write from an unmapped buffer", write(fd[1], p + 4096, 8), -1);
  want("its errno", errno, EFAULT);
  char a4[4] = {7, 7, 7, 7}; struct iovec v2[2] = {{a4, 4}, {p + 4096, 4}};
  errno = 0;
  want("readv of /dev/zero, the second iovec unmapped: the first's bytes", readv(z, v2, 2), 4);
  want("its errno untouched", errno, 0);
  want("its bytes read", a4[0] == 0 && a4[3] == 0, 1);
  static char page[4096], big[8192];
  int pf[2]; pipe(pf);
  memset(page, 'x', 4096); write(pf[1], page, 4096);
  memset(page, 'y', 4096); write(pf[1], page, 4096);
  struct iovec v3[2] = {{big, 4096}, {p + 4096, 4096}};
  errno = 0;
  want("readv of a pipe of two chunks of 4096, the second iovec unmapped: the first chunk", readv(pf[0], v3, 2), 4096);
  want("its errno untouched", errno, 0);
  want("its bytes read", big[0] == 'x' && big[4095] == 'x', 1);
  want("the second chunk left in the pipe", read(pf[0], big, 8192), 4096);
  want("its bytes", big[0] == 'y' && big[4095] == 'y', 1);
  errno = 0;
  want("uname into an unmapped buffer", uname((struct utsname *)(p + 4096)), -1);
  want("its errno", errno, EFAULT);
  want("no SIGSEGV", hits, 0);
  return bad;
}
