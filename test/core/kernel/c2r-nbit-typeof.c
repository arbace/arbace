/* A variable of a wide bit-field's own type, which typeof tells: 40 bits, so gcc 15.2 and ci print `t ffffffffff`. c2r and cgo give
   it the field's declared type and print `t ffffffffffffffff` (doc/core/SPEC.md §15.28: the unit has the declared types alone).
   In no list until they are cured. Arbace's own, EPL-1.0. */
#include <stdio.h>
struct s { unsigned long long b : 40; };
int main(void) { struct s s = {2}; typeof(s.b + 0) t = -1; printf("t %llx\n", (unsigned long long)t); return 0; }
