/* Queue 887 (after-tag 294; doc/core/SPEC.md §15.3): a TU defining malloc, external, a bump allocator that counts its calls.
   Linked with its hosted harness (c2r-reserved-malloc.main.c) it is the program's malloc: in the TU shape an external
   definition is `#[unsafe(no_mangle)]`, so c2r_rt's alloca, which takes its blocks from malloc by its symbol, would reach this
   one where ci's alloca takes the stack. A reserved identifier of the library (C17 7.1.3) in a hosted program; refused by name:
   c2r-expect: tu/(malloc) c2r-reserved malloc defined, a function of external linkage
   Arbace's own, EPL-1.0. */
#include <stddef.h>

int tu_mallocs;
static unsigned char pool[1024];
static size_t used;

void *malloc(size_t n) {
  void *p = pool + used;
  used += (n + 15) & ~(size_t)15;
  tu_mallocs++;
  return p;
}
