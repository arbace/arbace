#include <signal.h>
#include <stdlib.h>
static int g; static int seen;
static void on(int s) { seen = g; }
static void f(int *p) { *p = 1; raise(SIGUSR1); }
int main(void) { signal(SIGUSR1, on); f(&g); return seen != 1; }
