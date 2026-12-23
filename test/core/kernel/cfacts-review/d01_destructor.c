#include <stdlib.h>
#include <unistd.h>
static int g;
__attribute__((destructor)) static void fin(void) { _exit(g - 1); }
static void f(int *p) { *p = 1; exit(9); }
int main(void) { f(&g); }
