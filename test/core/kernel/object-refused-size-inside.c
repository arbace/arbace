/* The size of an array type is run where the type stands, also where only a member of a structure has it, a pointer to such an array, and the structure is written out in a declaration, in a cast or in a compound literal: a gardener's counts, each of which the size moves on. c2r reads no such size and refuses
   the three functions by name (doc/core/SPEC.md §15.63); printed without what the size does (C2R_FAULT type-body), each gives another number. Arbace's own, EPL-1.0. */
/* c2r-refused: an effect in an array size of a structure or union defined within a type */
/* c2r-mutant: type-body */
/* a bed more than was asked for, by the plan alone */
int sow(int beds)
{
	struct { long (*furrows)[beds++]; int depth; } *plan = 0;
	return beds * 10 + !plan;
}

/* what a basket weighs, so many times as there are layers with the two put on top */
int pick(const void *basket, int layers)
{
	int weight = ((struct { int weight; char (*layer)[layers += 2]; } *)basket)->weight;
	return weight * layers;
}

int one_more(int *pots);

/* a tray of six, and the pot that was counted for it */
int plant(int pots)
{
	int tray = (struct { int seeds; short (*holes)[one_more(&pots)]; }){ 6, 0 }.seeds;
	return tray * 100 + pots;
}
