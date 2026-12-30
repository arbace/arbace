/* K3 (doc/core/SPEC.md §15.50): a number of 128 bits in GNU's ms_abi goes by its address in gcc and in no way rustc promises: refused by
   name. The mutant prints the function as one of the unit's own convention. Judged by core-kernel c2r-objects-judge. Arbace's own, EPL-1.0. */
/* c2r-refused: wide: a function of attribute ms_abi that takes or gives a value of type int128 */
/* c2r-mutant: abi-c */
__attribute__((ms_abi)) long wide(__int128 a, long b) { return (long)(a >> 60) + b; }
