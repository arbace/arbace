#include "no/such_header.h" // { dg-error "no/such_header.h: No such file or directory" "" { target *-*-* } .+1 }
int main () { return 0; }
