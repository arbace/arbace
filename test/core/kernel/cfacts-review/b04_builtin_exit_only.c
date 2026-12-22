#include <stdlib.h>
#include <unistd.h>
static int g;
static void on_exit_(void) { _exit(g - 1); }
static void f2(int *p) { *p = 1; __builtin_exit(9); }
int main(int c, char **v) { atexit(on_exit_); f2(&g); }
