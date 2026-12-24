/* ci-run verdict: exit 0. fallocate, copy_file_range and close_range (crt-files-1224): ENOSYS in crt before. Each call's result and errno,
   the files' sizes, bytes and places, and which descriptors are left, as Linux has them; the modes only those every file system of a Linux
   host's has (0, KEEP_SIZE, PUNCH_HOLE). Checks itself: the exit status 1 and the line that differs, else 0. */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <unistd.h>
enum { UNSHARE = 2, CLOEXEC = 4 }; /* close_range's flags, which musl has no names for */

static int bad;
static void is(int line, long r, long want, int we) {
  int e = errno;
  if (r != want || (r < 0 && e != we)) { printf("line %d: %ld (errno %d), not %ld (%d)\n", line, r, r < 0 ? e : 0, want, we); bad = 1; }
}
#define IS(x, w) (errno = 0, is(__LINE__, (x), (w), 0))
#define ERR(x, e) (errno = 0, is(__LINE__, (x), -1, (e)))
static long size(int fd) { struct stat s; return fstat(fd, &s) ? -1 : s.st_size; }
static int openf(const char *n, int fl) { return open(n, fl, 0600); }
static int range(unsigned a, unsigned b, unsigned f) { return syscall(SYS_close_range, a, b, f); }
static int cloexec(int fd) { return fcntl(fd, F_GETFD); }

static void falloc(void) {
  char b[16] = {0};
  int p[2], fd = openf("ci-ranges-1.tmp", O_RDWR | O_CREAT | O_TRUNC), ro = openf("ci-ranges-1.tmp", O_RDONLY), dir = open(".", O_RDONLY | O_DIRECTORY);
  int path = open("ci-ranges-1.tmp", O_PATH), null = open("/dev/null", O_RDWR), app = openf("ci-ranges-1.tmp", O_WRONLY | O_APPEND);
  if (pipe(p)) bad = 1;
  IS(fallocate(fd, 0, 0, 10), 0); IS(size(fd), 10);
  IS(fallocate(fd, 0, 2, 3), 0); IS(size(fd), 10);
  IS(fallocate(fd, 0, 100, 28), 0); IS(size(fd), 128); IS(lseek(fd, 0, SEEK_CUR), 0);
  IS(fallocate(fd, FALLOC_FL_KEEP_SIZE, 0, 100000), 0); IS(size(fd), 128);
  IS(fallocate(app, 0, 0, 200), 0); IS(size(fd), 200);
  /* a hole, seen by read and by a shared mapping */
  IS(ftruncate(fd, 0), 0); IS(ftruncate(fd, 3 * 4096), 0);
  char *m = mmap(0, 3 * 4096, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
  if (m == MAP_FAILED) { bad = 1; return; }
  memset(m, 'x', 3 * 4096);
  IS(fallocate(fd, FALLOC_FL_PUNCH_HOLE | FALLOC_FL_KEEP_SIZE, 4090, 4100), 0); IS(size(fd), 3 * 4096);
  IS(m[4089], 'x'); IS(m[4090], 0); IS(m[5000], 0); IS(m[8189], 0); IS(m[8190], 'x');
  IS(pread(fd, b, 4, 4088), 4); IS(memcmp(b, "xx\0", 4), 0);
  IS(fallocate(fd, FALLOC_FL_PUNCH_HOLE | FALLOC_FL_KEEP_SIZE, 1 << 20, 10), 0); IS(size(fd), 3 * 4096); /* past the end */
  IS(fallocate(fd, 0, 3 * 4096, 4096), 0); IS(size(fd), 4 * 4096); IS(m[8190], 'x');
  /* the errors, in Linux's order */
  ERR(fallocate(-1, 999, -1, 0), EBADF); ERR(fallocate(77, 0, 0, 1), EBADF); ERR(fallocate(path, 0, 0, 1), EBADF);
  ERR(fallocate(fd, 0, -1, 10), EINVAL); ERR(fallocate(fd, 0, 0, 0), EINVAL); ERR(fallocate(fd, 0, 0, -1), EINVAL); ERR(fallocate(ro, 0x4000, 0, 0), EINVAL);
  ERR(fallocate(fd, 0x4000, 0, 1), EOPNOTSUPP); ERR(fallocate(fd, FALLOC_FL_PUNCH_HOLE, 0, 1), EOPNOTSUPP); ERR(fallocate(ro, FALLOC_FL_PUNCH_HOLE, 0, 1), EOPNOTSUPP);
  ERR(fallocate(ro, 0, 0, 1), EBADF); ERR(fallocate(dir, 0, 0, 1), EBADF); ERR(fallocate(p[0], 0, 0, 1), EBADF);
  ERR(fallocate(p[1], 0, 0, 1), ESPIPE); ERR(fallocate(null, 0, 0, 1), ENODEV); ERR(fallocate(fd, 0, INT64_MAX, 1), EFBIG); ERR(fallocate(fd, 0, INT64_MAX - 1, 100), EFBIG);
  IS(posix_fallocate(fd, 0, 5 * 4096), 0); IS(size(fd), 5 * 4096); IS(posix_fallocate(ro, 0, 1), EBADF); IS(posix_fallocate(fd, 0, 0), EINVAL);
  munmap(m, 3 * 4096);
  close(fd); close(ro); close(dir); close(path); close(null); close(app); close(p[0]); close(p[1]);
}

static void copy(void) {
  char b[64] = {0};
  int p[2], in = openf("ci-ranges-1.tmp", O_RDWR | O_CREAT | O_TRUNC), out = openf("ci-ranges-2.tmp", O_RDWR | O_CREAT | O_TRUNC);
  int ro = openf("ci-ranges-1.tmp", O_RDONLY), wo = openf("ci-ranges-2.tmp", O_WRONLY), app = openf("ci-ranges-2.tmp", O_WRONLY | O_APPEND), dir = open(".", O_RDONLY | O_DIRECTORY);
  int path = open("ci-ranges-1.tmp", O_PATH);
  off_t i, o;
  if (pipe(p)) bad = 1;
  IS(write(in, "abcdefghijklmnopqrstuvwxyz", 26), 26);
  /* the descriptions' own places */
  IS(lseek(in, 20, SEEK_SET), 20); IS(copy_file_range(in, 0, out, 0, 100, 0), 6); IS(lseek(in, 0, SEEK_CUR), 26); IS(lseek(out, 0, SEEK_CUR), 6);
  IS(copy_file_range(in, 0, out, 0, 100, 0), 0); IS(size(out), 6);
  /* places given: they move, the descriptions' do not */
  i = 3; o = 10; IS(copy_file_range(in, &i, out, &o, 4, 0), 4); IS(i, 7); IS(o, 14); IS(lseek(in, 0, SEEK_CUR), 26); IS(lseek(out, 0, SEEK_CUR), 6);
  IS(size(out), 14); IS(pread(out, b, 64, 0), 14); IS(memcmp(b, "uvwxyz\0\0\0\0defg", 14), 0);
  i = 0; IS(copy_file_range(ro, &i, wo, 0, 2, 0), 2); IS(i, 2); IS(lseek(wo, 0, SEEK_CUR), 2); IS(pread(out, b, 3, 0), 3); IS(memcmp(b, "abw", 3), 0);
  i = 26; o = 0; IS(copy_file_range(in, &i, out, &o, 5, 0), 0); IS(i, 26); IS(o, 0);
  i = 1000; IS(copy_file_range(in, &i, out, &o, 5, 0), 0); IS(i, 1000);
  i = 0; IS(copy_file_range(in, &i, out, &o, 0, 0), 0); IS(i, 0);
  /* one file: apart it copies, overlapping it does not */
  i = 0; o = 30; IS(copy_file_range(in, &i, in, &o, 5, 0), 5); IS(size(in), 35); IS(pread(in, b, 9, 26), 9); IS(memcmp(b, "\0\0\0\0abcde", 9), 0);
  i = 0; o = 3; ERR(copy_file_range(in, &i, in, &o, 5, 0), EINVAL); IS(i, 0); IS(o, 3); ERR(copy_file_range(in, &i, ro, &o, 5, 0), EBADF);
  i = 0; o = 5; IS(copy_file_range(in, &i, in, &o, 5, 0), 5); IS(pread(in, b, 12, 0), 12); IS(memcmp(b, "abcdeabcdekl", 12), 0);
  /* the errors, in Linux's order */
  i = o = 0;
  ERR(copy_file_range(-1, (void *)8, out, 0, 1, 1), EBADF); ERR(copy_file_range(in, (void *)8, 77, 0, 1, 1), EBADF); ERR(copy_file_range(path, 0, out, 0, 1, 0), EBADF);
  ERR(copy_file_range(in, (void *)8, out, 0, 1, 1), EFAULT); ERR(copy_file_range(in, 0, out, (void *)8, 0, 1), EFAULT); ERR(copy_file_range(dir, 0, out, 0, 1, 1), EINVAL);
  ERR(copy_file_range(dir, 0, out, 0, 1, 0), EISDIR); ERR(copy_file_range(in, 0, dir, 0, 1, 0), EISDIR); ERR(copy_file_range(p[0], 0, dir, 0, 1, 0), EISDIR);
  ERR(copy_file_range(p[0], 0, out, 0, 1, 0), EINVAL); ERR(copy_file_range(in, 0, p[1], 0, 1, 0), EINVAL);
  ERR(copy_file_range(wo, 0, out, 0, 1, 0), EBADF); ERR(copy_file_range(in, 0, ro, 0, 1, 0), EBADF); ERR(copy_file_range(in, 0, app, 0, 1, 0), EBADF);
  /* a place that cannot be stored: the bytes are copied, the other place moves */
  off_t *c = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  if (c == MAP_FAILED || mprotect(c, 4096, PROT_READ)) { bad = 1; return; }
  o = 40; ERR(copy_file_range(in, c, out, &o, 3, 0), EFAULT); IS(o, 43); IS(size(out), 43); IS(pread(out, b, 3, 40), 3); IS(memcmp(b, "abc", 3), 0);
  i = 0; ERR(copy_file_range(in, &i, out, c, 3, 0), EFAULT); IS(i, 3);
  munmap(c, 4096);
  close(in); close(out); close(ro); close(wo); close(app); close(dir); close(path); close(p[0]); close(p[1]);
}

static void closes(void) {
  int p[2], a = open(".", O_RDONLY);
  char b[2];
  if (a < 3 || pipe(p)) { bad = 1; return; }
  IS(dup2(a, 50), 50); IS(dup2(a, 52), 52); IS(dup2(p[1], 60), 60);
  ERR(range(50, 49, 0), EINVAL); ERR(range(50, 52, 1), EINVAL); ERR(range(50, 52, 8), EINVAL); ERR(range(50, 49, 8), EINVAL);
  IS(range(70, 80, 0), 0); IS(range(51, 51, 0), 0); IS(cloexec(50), 0);
  IS(range(50, 51, CLOEXEC), 0); IS(cloexec(50), 1); IS(cloexec(52), 0);
  IS(range(50, 52, UNSHARE), 0); ERR(cloexec(50), EBADF); ERR(cloexec(52), EBADF); IS(cloexec(60), 0); IS(cloexec(a), 0);
  IS(range(80, ~0U, 0), 0);
  close(p[1]); IS(write(60, "z", 1), 1); IS(range(53, ~0U, 0), 0); /* the last writer closed: the end */
  IS(read(p[0], b, 2), 1); IS(read(p[0], b, 2), 0); IS(dup2(a, 60), 60);
  IS(range(3, ~0U, CLOEXEC | UNSHARE), 0); IS(cloexec(a), 1); IS(cloexec(p[0]), 1); IS(cloexec(60), 1);
  IS(range(3, ~0U, 0), 0); ERR(cloexec(a), EBADF); ERR(cloexec(p[0]), EBADF); ERR(cloexec(60), EBADF); IS(range(3, ~0U, 0), 0);
}

int main(void) {
  falloc();
  copy();
  unlink("ci-ranges-1.tmp"); unlink("ci-ranges-2.tmp");
  closes();
  return bad;
}
