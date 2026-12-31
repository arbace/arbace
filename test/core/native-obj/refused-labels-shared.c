/* Our own writing (label-address-1230): a function made anew for each constant its asm statement asks has one static object for all its bodies, and the labels in it can be one body's alone.
 * nobj-refused: the labels of two functions
 * nobj-mutant: label-shared
 * nobj-mutant-arm64: label-shared
 */
static __attribute__((noinline)) unsigned long gate(int n, int i)
{
	static void *gates[] = { &&open, &&shut };
	asm volatile("" :: "i"(n));
	if (i > 5) goto open;
	if (i > 3) goto shut;
	return (unsigned long)gates[i & 1];
open:	return 1;
shut:	return 2;
}
unsigned long both(int i) { return gate(3, i) + gate(4, i); }
