#include <stdio.h>
#include <stdlib.h>
int div_(int a, int b) { return a / b; }
void quit_if(int yes) { if (yes) { printf("giving up\n"); exit(4); } }
void crash(void) { int *p = 0; *p = 1; }
