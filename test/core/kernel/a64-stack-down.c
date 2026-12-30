/* Memory of a length known only at run time, on the stack itself, for aarch64 (doc/core/SPEC.md §15.71): the entry that moves the stack makes a frame record, signs the address in it where the unit's options ask, takes the length off
   the stack pointer, aligns it to 16 and goes back by the record. Its harness prints how deep a call stands and what the memory holds. Arbace's own, EPL-1.0. */
/* c2r-flags: -mbranch-protection=standard */
/* c2r-text: "hint 25", "stp x29, x30, [sp, -16]!", "mov x29, sp", "sub x9, sp, x0", "and sp, x9, -16", "mov x0, sp", "bl {on}" */
/* c2r-text: "bl {on}", "mov sp, x29", "ldp x29, x30, [sp], 16", "hint 29", "ret" */
/* c2r-mutant: down-still */
/* c2r-mutant: ra-options */
extern void sounded(int line);
int fathoms(int n) {
  int sum = 0;
  if (n > 3) { char *lead = __builtin_alloca(n); lead[0] = 2; lead[n - 1] = 3; sounded(n); sum = lead[0] * 10 + lead[n - 1]; }
  sounded(-n);
  return sum + n;
}
long knots(int n) { long rope[n]; for (int i = 0; i < n; i++) rope[i] = i * i; sounded(n); return rope[n - 1] + (long)sizeof rope; }
