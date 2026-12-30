/* Our own writing (cfi-1229): what an unwinder runs on its way through a function (a landing pad, a personality) isn't written, so the option that asks it is refused by name. */
/* nobj-opts: -fasynchronous-unwind-tables -fexceptions */
/* nobj-refused: the option -fexceptions */
void latch(int *); int hatch(int depth) { int bolt __attribute__((cleanup(latch))) = depth; return bolt + 1; }
