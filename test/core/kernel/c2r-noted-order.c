/* What the checker notes of a unit, an effect gcc gives that no operation shows, refused by name as ci's builder refuses it (c2r-hosted-noted-1226): a
   structure's scalars in the other byte order, printed in x86-64's own before. Arbace's own, EPL-1.0.
   c2r-expect: (unit) c2r-symbol the attribute scalar_storage_order, which c2r does not print
   c2r-refused: c2r-symbol */
#include <stdio.h>
struct __attribute__ ((scalar_storage_order ("big-endian"))) wire { int length; };
int main (void)
{
  struct wire w = { 1 };
  printf ("%d\n", *(unsigned char *) &w);
  return 0;
}
