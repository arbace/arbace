/* ci-run verdict: exit 0. A directory's position is its open file description's, which a child kept it over its execve shares: the
   parent reads two entries, the child the next two at the descriptor it kept, the parent the four left and then the end, each name once;
   lseek to 0 reads all eight again, and SEEK_CUR tells where the child stopped. crt listed the directory whole at the first getdents64
   of each process, so the parent read the six after its own two, the child's two again (crt-dir-share-1225). Prints the steps that
   fail; its status is their number. */
#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <spawn.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <unistd.h>
extern char **environ;
static int bad, seen;
static char names[16][16];
static void ck(int n, int ok) { if (!ok) printf("step %d: errno %d\n", n, errno), fflush(stdout), bad++; errno = 0; }
/* getdents64 of size bytes: the entries given, their names kept in names (each one new, else -1) */
static int dents(int d, int size, int keep) {
  char b[4096];
  long n = syscall(SYS_getdents64, d, b, size);
  int k = 0;
  if (n < 0) return -2;
  for (long i = 0; i < n; k++) {
    unsigned short r = *(unsigned short *)(b + i + 16);
    char *name = b + i + 19;
    if (keep) {
      for (int j = 0; j < seen; j++) if (!strcmp(names[j], name)) return -1;
      if (seen < 16) snprintf(names[seen++], 16, "%s", name);
    }
    i += r;
  }
  return k;
}
int main(int argc, char **argv) {
  if (argc > 1) return dents(39, 48, 0) == 2 ? 0 : 1;
  char d[] = "dir-shared.XXXXXX", f[64];
  int s, p;
  if (!mkdtemp(d)) return 99;
  for (int i = 0; i < 6; i++) snprintf(f, sizeof f, "%s/f%d", d, i), close(open(f, O_CREAT | O_WRONLY, 0600));
  int k = open(d, O_RDONLY | O_DIRECTORY);
  ck(1, k >= 0);
  ck(2, dents(k, 48, 1) == 2);
  posix_spawn_file_actions_t fa;
  char *a[] = {argv[0], "child", 0};
  posix_spawn_file_actions_init(&fa), posix_spawn_file_actions_adddup2(&fa, k, 39);
  ck(3, !posix_spawn(&p, argv[0], &fa, 0, a, environ) && waitpid(p, &s, 0) == p && s == 0);
  long at = lseek(k, 0, SEEK_CUR);
  ck(4, dents(k, 4096, 1) == 4); /* the child's two not given again */
  ck(5, dents(k, 4096, 1) == 0 && seen == 6);
  ck(6, lseek(k, at, SEEK_SET) == at && dents(k, 4096, 0) == 4); /* SEEK_CUR after the child: where it stopped */
  ck(7, lseek(k, 0, SEEK_SET) == 0 && dents(k, 4096, 0) == 8);
  close(k);
  for (int i = 0; i < 6; i++) snprintf(f, sizeof f, "%s/f%d", d, i), unlink(f);
  ck(8, !rmdir(d));
  return bad;
}
