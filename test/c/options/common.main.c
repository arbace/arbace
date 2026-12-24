#include <stdio.h>
int shared;
int get_shared(void);
int main(void) { shared = 7; printf("%d\n", get_shared()); return 0; }
