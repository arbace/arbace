/* object-auto-tag's calls */
#include <stdio.h>
unsigned long cart (unsigned long), train (unsigned long), shoes (unsigned long); int size (int), whole (int), count (int), inner (int); long where (void);
int main (void)
{
	for (int i = 0; i < 9; i += 2) printf ("%lu %lu %lu %d %d %d %d\n", cart (i * 7), train (i), shoes (i * 5), size (i), whole (i * 300), count (i), inner (i));
	printf ("%ld\n", where ());
	return 0;
}
