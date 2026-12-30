/* #pragma redefine_extname: the call went to the old name (c2r-noted-order.c). Arbace's own, EPL-1.0.
   c2r-expect: (unit) c2r-symbol #pragma redefine_extname, which c2r does not print
   c2r-refused: c2r-symbol */
#pragma redefine_extname shown puts
extern int shown (const char *);
int main (void) { return shown ("x") < 0; }
