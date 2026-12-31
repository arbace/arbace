/* Our own writing (label-address-1230): the distance of two labels in a static object, as a machine with short tables has it: the assembler's to know, not asked of it yet.
 * nobj-refused: the distance of two labels
 * nobj-mutant: label-distance
 * nobj-mutant-arm64: label-distance
 */
int step(int i)
{
	static const int far[] = { &&walk - &&walk, &&run - &&walk };
	if (i > 5) goto walk;
	if (i > 3) goto run;
	return far[i & 1];
walk:	return 1;
run:	return 2;
}
