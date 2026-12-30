/* What a unit's options ask of memory of a length known only at run time (doc/core/SPEC.md §15.71): an array of it is zero under -ftrivial-auto-var-init=zero, as gcc 15.2 has it (alloca's is not, in either); the entry
   that moves the stack goes back through the kernel's return thunk. The harness, object-stack-down-options.main.c, soils the stack before each call and has the thunk. Arbace's own, EPL-1.0. */
/* c2r-flags: -ftrivial-auto-var-init=zero -fcf-protection=none -mfunction-return=thunk-extern */
/* c2r-text: "leave", "jmp __x86_return_thunk" */
/* c2r-mutant: zero-init */
/* c2r-mutant: ra-options */
extern int soiled(const void *p, unsigned long n);
int shelf(int n) { long jar[n]; return soiled(jar, sizeof jar); }
int shelves(int n, int m) { short jar[n][m]; jar[1][2] = 5; return soiled(jar, sizeof jar) * 10 + jar[1][2]; }
