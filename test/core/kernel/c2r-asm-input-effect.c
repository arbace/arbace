/* Item 480's fix round (the review of c2r-line-1222, N2; its probe rv-asm-ineff.c): an empty asm template whose only effect
   is an input's (`x++`), in a function the C shim can hold whole. build/empty-asm? asks the outputs alone since the user's
   ruling 2026-12-21 ("inputs as gcc, outputs refused"; ci's asm-refs! evaluates the input), so the census names it
   :asm-barrier and no :asm; c2r's barrier-asm? still counts an input's effect (a barrier prints nothing, and x++ would be
   lost), so it is no barrier. At 68063d695 g was refused "an empty asm template"; since a7656084f it is a candidate, and the
   shim held it whole. Since cgo-alias-1224 ci's lowering makes the input a statement beside the asm: g is plain Rust (gcc and ci print `2 3`).
   c2r-run: equal
   Arbace's own, EPL-1.0. */
#include <stdio.h>
int g(int x) { asm volatile("" : : "r"(x++)); return x; }

/* a volatile read a cast spells: a statement beside the asm too, a read_volatile (cgo-alias-1224) */
int h(int *p) { asm volatile("" : : "r"(*(volatile int *) p)); return *p; }

int main(void) { int x = 3; printf("%d %d\n", g(1), h(&x)); return 0; }
