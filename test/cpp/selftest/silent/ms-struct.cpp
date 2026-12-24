#include <stdio.h>
struct __attribute__((ms_struct)) M { char a; int b : 4; char c; };
struct G { char a; int b : 4; char c; };
int main() { printf("%d %d\n", (int)sizeof(M), (int)sizeof(G)); return 0; }
