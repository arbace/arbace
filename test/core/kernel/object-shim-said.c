/* A function whose asm statement no rule of c2r's covers, a statement that takes every register but one (doc/core/SPEC.md §15.64): the C shim holds
   it, the unit is printed, and the function's row in ID.fns.tsv says that it is the shim's and why. Arbace's own, EPL-1.0. */
/* c2r-shim: crowded clobber */
/* c2r-mutant: shim-silent */
int crowded(int v) {
  int r;
  asm volatile("leal 3(%1), %0" : "=a" (r) : "D" (v) : "rbx", "rcx", "rdx", "rsi", "rbp", "r8", "r9", "r10", "r11", "r12", "r13", "r14", "r15");
  return r;
}
int beside(int v) { return crowded(v) * 2; }
