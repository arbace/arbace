/* object-loop-aligned.c's rule where only one of the two objects is aligned past its type (doc/core/SPEC.md §65): the field was asked of a
   number, which rustc refuses. Arbace's own, EPL-1.0. */
/* c2r-mutant: loop-scope-wrapped */
#define WIDE __attribute__((aligned(64)))
int planks(int need)
{
  WIDE int cut = need;
  int sawn = 0;
  do {
    int cut = 4;
    sawn += cut;
  } while (sawn < cut);
  return sawn;
}
