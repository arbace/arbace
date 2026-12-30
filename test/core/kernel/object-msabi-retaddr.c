/* K3 (doc/core/SPEC.md §15.50, §15.36): the wrapper that hands a function its return address knows the unit's own convention alone: a
   function of ms_abi that asks for it is refused by name. The mutant writes the address into a register of the other one's.
   Judged by core-kernel c2r-objects-judge. Arbace's own, EPL-1.0. */
/* c2r-refused: whence: the return address of whence: a function of attribute ms_abi */
/* c2r-mutant: ra-msabi */
__attribute__((ms_abi, noinline)) unsigned long whence(unsigned long a, unsigned long b, void **from) { *from = __builtin_return_address(0); return a * 10 + b; }
/* an inline one hands on its caller's: nothing here asks where its own arguments stand */
static inline __attribute__((ms_abi, always_inline)) void *outer(int a) { return a ? __builtin_return_address(0) : (void *)0; }
void *plain(int a) { return outer(a); }
