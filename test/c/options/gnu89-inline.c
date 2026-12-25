/* c-options-1224: an inline definition of a name musl defines, no other declaration: since C99 gcc emits no body (the call is
   musl's rand, 0 printed); under -fgnu89-inline the body is emitted and called (1). The raise must carry the option
   (arbace.kernel.cstruct's :c.gnu89-inline): bin/ci options --roads' cstruct judge links the lowered unit again */
#include <stdio.h>
inline int rand(void) { return 42; }
int main(void) { printf("%d\n", rand() == 42); return 0; }
