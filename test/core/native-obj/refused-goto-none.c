/* Our own writing (lm-goto-1231): a jump to an address of a function that takes no label's: nobody can say where it goes.
 * nobj-refused: a goto * in a function that takes no label's address
 */
int nowhere(const void *to, int i)
{
	if (i > 5) goto *to;
	return i;
}
