/* Item 281 (the VM's c282): an object's alias is the object, one address (gcc's alias attribute of a variable). */
#include <stdio.h>
int x = 5;
extern int y __attribute__ ((alias ("x")));
int main (void) { y = 7; printf ("object %d %d %d\n", x, y, &x == &y); return 0; }
