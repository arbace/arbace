/* Our own writing. nobj-refused: a register that isn't its constraint's
 * nobj-with: --hosted */
double odd(double x) { register double r __asm__("xmm2") = x; __asm__("addsd %0, %0" : "+x"(r) : : "xmm2"); return r; }
