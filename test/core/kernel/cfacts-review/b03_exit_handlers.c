#include <stdlib.h>
#include <unistd.h>
static int g, h;
static void on_exit_(void) { _exit(g + h - 2); }
static void f(int *p) { *p = 1; exit(9); }
static void f2(int *p) { *p = 1; __builtin_exit(9); }
int main(int c, char **v) { atexit(on_exit_); h = 1; if (c > 1) f(&g); f2(&g); }
