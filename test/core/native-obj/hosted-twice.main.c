/* Our own writing: the caller of hosted-twice.c. */
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
long again(long, long, long); int count(int); double floats(double, double); long nested(long); int child(int); long turns(long); int held(int); int hidden(int);
int seven(void) { return 7; }
static long sum;
long note(long a, long b) { sum = sum * 31 + a * 7 + b; return (sum & 1023) + 1; }
int waits(int pid) { int st; waitpid(pid, &st, 0); return WEXITSTATUS(st); }
double half(double x) { return x / 2; }
int main(void) {
  printf("%ld\n", again(1, 2, 3)); printf("%ld\n", again(-4, 50, 6)); printf("%d\n", count(5)); printf("%a\n", floats(3.5, 0.1)); printf("%ld %ld\n", nested(3), nested(40));
  printf("%ld\n", turns(6)); printf("%d\n", child(7)); printf("%d\n", child(3)); printf("%d %d\n", held(7), held(2)); printf("%d\n", hidden(5)); printf("%ld\n", sum); return 0;
}
