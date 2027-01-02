/* Our own writing: three doubles by value. A structure of more than 16 bytes is handed over as the address of a copy, but not one of up to four members that are
 * all of one floating type: these three go in d0 to d2. With five doubles, or with a member of another type among them, it would be the address again. */
/* nobj-without: -mgeneral-regs-only */
/* nobj-refused: floating or vector members alone passed by value */
/* nobj-mutant: aggr-floats */
struct vertex { double east, north, up; };
extern void plot(struct vertex);
void replot(struct vertex *from) { plot(*from); }
