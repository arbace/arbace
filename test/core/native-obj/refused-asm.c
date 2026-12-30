/* Our own writing. nobj-refused: no general register */
double up(double x) { __asm__("fld1; faddp" : "+t"(x)); return x; }
