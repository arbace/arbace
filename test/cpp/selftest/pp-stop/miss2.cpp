int f (int x) { return x + 1; }
#include "no/such_header.h"
int main () { return f (1) - 2; }
