/* Our own writing: a row of characters filled at once, in a unit whose processor takes no access out of line. */
/* nobj-opts-arm64: -mstrict-align */
/* nobj-refused: written whole and aligned to 1 */
/* nobj-mutant: strict-any */
extern void spell(char *);
int first(void) { char word[13] = "a"; spell(word); return word[0]; }
