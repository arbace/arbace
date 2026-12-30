/* The harness of object-asm-noreturn-not.c: how each function leaves. Arbace's own, EPL-1.0. */
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>
int cleaned(int), again(int), between(int), output(int), clobbers(int);
int work(int a) { return a * 3; }
void leave(int a) { _exit(40 + a); }
static void ends(const char *n, int (*f)(int), int a)
{
	int st;
	pid_t p = fork();
	if (!p) { f(a); _exit(0); }
	waitpid(p, &st, 0);
	if (WIFSIGNALED(st)) printf("%s %d: %s\n", n, a, strsignal(WTERMSIG(st)));
	else printf("%s %d: leaves with %d\n", n, a, WEXITSTATUS(st));
	fflush(stdout);
}
int main(void)
{
	ends("cleaned", cleaned, 1); ends("again", again, 2); ends("between", between, 3); ends("output", output, 4); ends("clobbers", clobbers, 5);
	return 0;
}
