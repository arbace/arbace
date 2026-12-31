/* Our own writing: a whole program over musl, of what a shell asks of a C library: signals, a jump out of a handler with its mask, vfork and exec, times, the environment, directories */
#define _GNU_SOURCE
#include <dirent.h>
#include <setjmp.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>
#include <glob.h>
#include <fnmatch.h>
static sigjmp_buf back; static volatile sig_atomic_t seen;
static void on(int s) { seen += s; siglongjmp(back, s); }
int main(int argc, char **argv, char **envp) {
  if (argc > 1 && !strcmp(argv[1], "child")) { printf("child: %s\n", getenv("LEAP")); return 9; }
  struct sigaction a = { .sa_handler = on }; sigemptyset(&a.sa_mask); sigaction(SIGUSR1, &a, 0); sigaction(SIGSEGV, &a, 0);
  sigset_t now; int r = sigsetjmp(back, 1);
  if (r == 0) raise(SIGUSR1);
  sigprocmask(SIG_BLOCK, 0, &now); printf("%d %d %d\n", r == SIGUSR1, (int) seen, sigismember(&now, SIGUSR1));
  if (r == SIGUSR1) { volatile int *none = 0; if (!(r = sigsetjmp(back, 1))) *none = 1; printf("%d %d\n", r == SIGSEGV, (int) seen); }
  setenv("LEAP", "far", 1); fflush(stdout); int st; pid_t p = vfork(); if (!p) { char *v[] = { argv[0], "child", 0 }; execv("/proc/self/exe", v); _exit(127); }
  waitpid(p, &st, 0); printf("%d\n", WEXITSTATUS(st));
  struct tm t; time_t w = 1798761600; gmtime_r(&w, &t); char b[64]; strftime(b, sizeof b, "%Y-%m-%d %j %A", &t); puts(b);
  FILE *q = popen("echo from a shell; exit 3", "r"); if (q && fgets(b, sizeof b, q)) fputs(b, stdout); printf("%d\n", q ? WEXITSTATUS(pclose(q)) : -1);
  glob_t g; if (!glob("/etc/host*", 0, 0, &g)) { printf("%d\n", g.gl_pathc > 0); globfree(&g); } printf("%d %d\n", fnmatch("*.[ch]", "leap.c", 0), fnmatch("*.[ch]", "leap.o", 0) != 0);
  DIR *d = opendir("/proc/self"); int n = 0; struct dirent *e; while ((e = readdir(d))) n += !strcmp(e->d_name, "exe"); closedir(d); printf("%d\n", n); return 0;
}
