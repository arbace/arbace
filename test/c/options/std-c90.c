#include <stdio.h>
int main(void) {
  int x = 4 //**/ 2
  ;
#ifdef __STDC_VERSION__
  long v = __STDC_VERSION__;
#else
  long v = 0;
#endif
  printf("%d %ld\n", x, v);
  return 0;
}
