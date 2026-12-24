/* ci-run verdict: exit 0. A file's mapping that mremap grows is the file's still: its new pages the file's next ones, a shared one's
   writes in the file; or the call is refused (EOPNOTSUPP, ci's until crt-diff-1224) and the old mapping stands. Linux grows it. Before c-silent-2-1223
   ci gave a private copy with zeros past its end. Checks itself. */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>

#define P 65536L
static char page[P];

int main(void) {
  static const int kinds[] = {MAP_SHARED, MAP_PRIVATE};
  int fd = open("ci-mremap-file.tmp", O_RDWR | O_CREAT | O_TRUNC, 0600);
  if (fd < 0) return 1;
  unlink("ci-mremap-file.tmp");
  for (int i = 0; i < 3; i++) {
    memset(page, 'a' + i, P);
    if (write(fd, page, P) != P) return 2;
  }
  for (int i = 0; i < 2; i++) {
    char c, *p = mmap(0, P, PROT_READ | PROT_WRITE, kinds[i], fd, 0), *q;
    if (p == MAP_FAILED) return 3;
    q = mremap(p, P, 2 * P, MREMAP_MAYMOVE);
    if (q == MAP_FAILED) {
      if (errno != EOPNOTSUPP) return printf("kind %d: errno %d\n", kinds[i], errno), 4;
      q = p;
    } else {
      if (q[P] != 'b' || q[2 * P - 1] != 'b') return printf("kind %d: the new page has %d\n", kinds[i], q[P]), 5;
      q[P] = 'B';
      if (pread(fd, &c, 1, P) != 1 || c != (i ? 'b' : 'B')) return printf("kind %d: the file has %d\n", kinds[i], c), 6;
      q[P] = 'b';
    }
    if (q[0] != 'a') return 7;
    q[1] = 'A';
    if (pread(fd, &c, 1, 1) != 1 || c != (i ? 'a' : 'A')) return printf("kind %d: the file's first page has %d\n", kinds[i], c), 8;
    q[1] = 'a';
    /* shorter stays where it is */
    char *r = mmap(0, 2 * P, PROT_READ, kinds[i], fd, P);
    if (r == MAP_FAILED || mremap(r, 2 * P, P, 0) != r || r[0] != 'b') return 9;
  }
  return 0;
}
