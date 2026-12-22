extern int nowhere (void);
int main (void) { return __builtin_constant_p (__builtin_nan ("") < 1.0) ? 122 : 123; }
