#include <stdio.h>
int main(void) { const char s[] = "été"; printf("%zu %d %d\n", sizeof s, (unsigned char)s[0], 'A'); return 0; }
