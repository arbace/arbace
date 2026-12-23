/* crossing 2: an argument. The caller passes unsigned what the definition takes as int. */
#include <stdio.h>
int sign(unsigned);
int sign16(unsigned short);
int main(void) { printf("%d %d\n", sign(4294967295u), sign16(65535)); return 0; }
