/* object-shim-init's calls */
#include <stdio.h>
int depth(int), raise(int), run_time(unsigned), told(int);
int main(void) { for (int i = 1; i < 90; i = i * 3 + 1) printf("%d %d %d %d\n", depth(i), raise(i), run_time(i), told(i)); return 0; }
