#define _GNU_SOURCE
#include <stdlib.h>
static int f(char **const *p) { char **a = *p; setenv("RV_X", "1", 1); return a != *p; }
int main(void) { extern char **environ; char *none[] = {0}; environ = none; return !f(&environ); }
