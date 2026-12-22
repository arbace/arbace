extern int nowhere (void);
int main (void) { return __builtin_constant_p (__builtin_nanl ("") < 1.0L) ? 124 : 125; }
