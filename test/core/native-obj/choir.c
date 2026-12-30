/* Our own writing (khost-1226), a choir's evenings: a condition whose left side nobody knows and whose right side decides it. What it leaves out is no code, and the left side's own call happens.
 * nobj-no-undef: missing
 * nobj-mutant: choice-left
 */
extern int missing(int), knock(int);
int evening(int voices) { int spare = 0; if (knock(voices) && spare) missing(voices); return voices + spare; }
int matinee(int voices) { int full = 1; if (voices > 4 || full) return voices * 2; return missing(voices); }
int tour(int voices, int towns) { int bus = 0, sung = 0; for (; towns > 0; towns--) { sung += voices; if ((knock(towns) || sung > 9) && bus) sung = missing(sung); } return sung; }
/* here the right side is asked */
int encore(int voices, int claps) { int two = 2; if (voices > 1 && claps > two) return knock(claps); return voices || claps < two; }
