/* K3-S7 (doc/core/SPEC.md §15.19): a unit of data alone, no function, each object external, its Rust crate the statics.
   Arbace's own, EPL-1.0. */
/* c2r-mutant: data-unit */
const unsigned char squares[] = { 0, 1, 4, 9, 16, 25 };
int start = 7;
