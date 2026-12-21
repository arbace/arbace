extern int nowhere (void);
int main (void) { return __builtin_constant_p ((1e308 + 1.0i) * 10.0) ? 17 : 27; }
