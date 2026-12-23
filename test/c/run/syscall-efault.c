/* ci-run verdict: exit 0. A system call's buffer that runs into an unmapped page (the c-left-rows review's row 21, point 4):
   Linux moves what is mapped and answers the short count, EFAULT when not one byte is, and never raises SIGSEGV; ci raised
   it to the program's handler (crt's W faulted). read(2) and readv(2) of /dev/zero into a buffer whose last 8 bytes lie
   past the mapping's end answer 8 (read_iter_zero's short count); read(2) and write(2) of a buffer whose first byte is not
   mapped answer EFAULT, and so does uname(2) into an unmapped buffer; readv(2) of /dev/zero whose second iovec is not
   mapped answers the first's 4 bytes, errno untouched (the c-left-rows re-check's rvclr2-readv.c), and so does readv(2)
   of a pipe holding two chunks of 4 (two writes): Linux's pipe copies a chunk whole or not at all, so one chunk of 16
   across both iovecs is EFAULT on Linux, crt's named limit (SPEC §12.1), and no line here. Checks itself (gcc's run on
   x86-64 to confirm). */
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
  int pf[2]; pipe(pf); write(pf[1], "0123", 4); write(pf[1], "4567", 4);
  errno = 0;
  want("readv of a pipe of two chunks, the second iovec unmapped: the first chunk", readv(pf[0], v2, 2), 4);
  want("its errno untouched", errno, 0);
  want("its bytes read", a4[0] == '0' && a4[3] == '3', 1);
  errno = 0;
  want("uname into an unmapped buffer", uname((struct utsname *)(p + 4096)), -1);
  want("its errno", errno, EFAULT);
  want("no SIGSEGV", hits, 0);
  return bad;
}
