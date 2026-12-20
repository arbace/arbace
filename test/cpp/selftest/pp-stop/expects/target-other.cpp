#include "no/such_header.h" // { dg-error "no/such_header.h: No such file or directory" "" { target c } }
int main () { return 0; }
