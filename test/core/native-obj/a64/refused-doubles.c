/* Our own writing: three doubles by value, which the convention hands over in d0 to d2 though they are past 16 bytes: no address of a copy, as five or an odd one among them. */
/* nobj-without: -mgeneral-regs-only */
/* nobj-refused: floating or vector members alone passed by value */
/* nobj-mutant: aggr-floats */
struct vertex { double east, north, up; };
extern void plot(struct vertex);
void replot(struct vertex *from) { plot(*from); }
