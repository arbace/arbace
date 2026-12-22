#include <string.h>
int main (void) { double d = __builtin_nan ("1"); unsigned long long u; memcpy (&u, &d, 8); return (int) (u & 0xff); }
