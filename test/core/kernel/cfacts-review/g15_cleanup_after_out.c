#include <stdlib.h>
#include <unistd.h>
static int g;
static void fin(void) { _exit(g - 1); }
static void leave(int *z) { exit(3); }
static void f(int *p) { int z __attribute__((cleanup(leave))) = 1; *p = 1; }
static void in(int *p) { *p = 1; { int z __attribute__((cleanup(leave))) = 1; } }
int main(int c, char **v) { atexit(fin); if (c > 1) in(&g); f(&g); }
