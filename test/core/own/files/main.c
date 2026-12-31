#include <stdio.h>
#include "price.h"
int main(void) { struct item i = {3, 250}; printf("%d\n", total(&i)); return 0; }
