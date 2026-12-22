/* The harness of c2r-tu-alias-obj.c (queue 831's fix round): the object written through its alias. Arbace's own, EPL-1.0. */
#include <stdio.h>
extern int tu_obj_alias;
int tu_get(void);
int main(void) { int a = tu_get(); tu_obj_alias = 9; printf("%d %d\n", a, tu_get()); return 0; }
