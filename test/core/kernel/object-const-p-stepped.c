/* __builtin_constant_p of the difference of two addresses in one object, where gcc's front end must answer: at file scope, in a block's static initializer and in __builtin_choose_expr's choice
   (doc/core/SPEC.md §15.3). It has the difference of a part's address and the object's, and of the object's moved by a number, not of a part's moved further, whatever the type it is moved by.
   A garden bed: rows of plants, a path beside them, and how far a plant stands from the gate. Judged against gcc's object with object-const-p-stepped.main.c. Arbace's own, EPL-1.0. */
/* c2r-mutant: const-p-stepped */
#define KNOWN(x) (__builtin_constant_p (x) ? 'y' : 'n')
#define PICK(x) __builtin_choose_expr (__builtin_constant_p (x), 'y', 'n')
struct plant { short height; char leaves, buds; };
struct bed { char path[6]; char gate[10]; struct plant row[4]; int water; };
struct bed bed;
char soil[48];
struct plant spare[6];

/* a part's address, or the whole object's moved */
char stands[] = { KNOWN (&soil[9] - soil), KNOWN (soil + 9 - soil), KNOWN ((char *) ((struct plant *) soil + 2) - soil), KNOWN ((char *) &spare[2].buds - (char *) spare),
	KNOWN (&bed.gate[3] - bed.path), KNOWN ((char *) &bed.water - (char *) &bed), KNOWN (&spare[4] - &spare[1]), 0 };
/* a part's moved: by its own type, by another, on either side, and by a member of another */
char moved[] = { KNOWN (&soil[9] + 2 - soil), KNOWN ((char *) ((struct plant *) &soil[8] + 2) - soil), KNOWN (soil - (&soil[9] + 2)), KNOWN ((char *) &((struct plant *) &soil[8])->buds - soil),
	KNOWN (bed.gate + 3 - bed.path), KNOWN ((char *) (&bed.water + 1) - (char *) &bed), KNOWN (&spare[1] + 3 - spare), 0 };
/* the same two asked as numbers, or compared */
char numbers[] = { KNOWN ((unsigned long) (&soil[9] + 2) - (unsigned long) soil), KNOWN (&soil[9] + 2 == soil), KNOWN ((char *) ((struct plant *) &soil[8] + 2) > soil), 0 };

const char *in_a_block (void)
{
	static char said[] = { KNOWN (&soil[9] - soil), KNOWN (&soil[9] + 2 - soil), PICK (&spare[4] - &spare[1]), PICK ((char *) ((struct plant *) &soil[8] + 2) - soil), 0 };
	return said;
}
long from_the_gate (int plant) { return (char *) (&bed.row[plant] + 1) - bed.gate; }
