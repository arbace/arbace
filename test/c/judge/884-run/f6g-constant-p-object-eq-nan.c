extern int nowhere (void);
double d = 1.0; int main (void) { return __builtin_constant_p (d == __builtin_nan ("")) ? 7 : 70; }
