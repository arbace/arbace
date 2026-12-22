/* c406, a finding out of scope (ci's builder, SPEC §7.9; 854f's F7): __builtin_LINE () after a #line. gcc's fold_builtin_LINE
   takes the call's location's line, which should be the presumed one (100, as __LINE__'s); ci's builder takes the form's raw
   line (8) */
#include <stdio.h>
int main (void)
{
#line 100
  printf ("%d %d\n", __builtin_LINE (), __LINE__);
  return 0;
}
