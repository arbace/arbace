/* Our own writing (label-address-1230): the distance of two labels in a member of a static structure, as a machine with short tables has it: the assembler's to know, not asked of it yet.
 * nobj-refused: the distance of two labels
 * nobj-mutant: label-distance
 * nobj-mutant-arm64: label-distance
 */
struct toll { short coins; int way; };
int toll(int carts)
{
	static const struct toll gate = { 3, (int) (&&shut - &&open) };
	if (carts > gate.coins) goto open;
	if (carts) goto shut;
	return gate.way > 0;
open:	return carts * gate.coins;
shut:	return -carts;
}
