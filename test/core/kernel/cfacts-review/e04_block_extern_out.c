#include <stdlib.h>
#include <stdio.h>
static void f(int *d) { extern int opterr_; *d = 5; if (opterr_ != 5) abort(); }
int main(void) { extern int opterr_; f(&opterr_); return 0; }
int opterr_ = 1;
