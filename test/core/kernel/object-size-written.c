/* A local written in an array's size alone, then an asm statement's "ri" operand: its value is the size's, no immediate of its initializer (doc/core/SPEC.md §15.34;
   small-c2-1231). Judged with object-size-written.main.c. Arbace's own. */
/* c2r-mutant: type-unsaid */
int notch(int n) { int k = 0, r; int v[(k = n) + 1]; v[0] = 1; __asm__("movl %1, %0" : "=r"(r) : "ri"(k)); return r + v[0]; }
int groove(int n) { int k = 0, r; int v[(k = n) + 1]; v[0] = 1; __asm__("movl %1, %0" : "=r"(r) : "ri"(k + 2)); return k ? r + v[0] : -1; }
