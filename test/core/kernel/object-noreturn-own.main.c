/* The harness of object-noreturn-own.c: where each of them ends. Arbace's own, EPL-1.0. */
#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
void over(int), last(int), ways(int, int), once(int), doubtful(int), ping(int);
int comes(int);
int work(int a) { printf(" work %d", a); return a * 3; }
__attribute__((noreturn)) void quit(int a) { printf(" quit %d\n", a); fflush(stdout); _exit(a & 63); }
static void way0(int a) { ways(0, a); }
static void way1(int a) { ways(1, a); }
static void both(int a) { printf(" %d", comes(a)); comes(a + 4); }
static void ends(const char *n, void (*f)(int), int a)
{
	int st;
	pid_t p;
	printf("%s", n);
	fflush(stdout);
	if (!(p = fork())) { f(a); _exit(99); }
	waitpid(p, &st, 0);
	printf("%s: %d\n", n, WIFEXITED(st) ? WEXITSTATUS(st) : -1);
}
int main(void)
{
	ends("over", over, 3); ends("last", last, 41); ends("way0", way0, 4); ends("way1", way1, 5);
	ends("once", once, 6); ends("doubtful", doubtful, 8); ends("ping", ping, 3); ends("both", both, 2);
	return 0;
}
