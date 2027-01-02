/* A unit that defines the library's functions itself, each by the builtin of its name (doc/core/SPEC.md §15.42): gcc computes these builtins without a call, whatever the options say of the
   names, so abs isn't a call of itself; and where the unit's own function counts its calls, the builtin's name doesn't come to it.
   Judged with object-builtin-own.main.c. Arbace's own. */
/* c2r-mutant: builtin-own */
int counted;
int abs(int x) { counted++; return __builtin_abs(x); }
long labs(long x) { counted++; return __builtin_labs(x); }
double fabs(double x) { counted++; return __builtin_fabs(x); }
float fabsf(float x) { counted++; return __builtin_fabsf(x); }
double copysign(double x, double y) { counted++; return __builtin_copysign(x, y); }
int isascii(int c) { counted++; return __builtin_isascii(c); }
int toascii(int c) { counted++; return __builtin_toascii(c); }
int apart(int x, double y) { return __builtin_abs(x) + (int)__builtin_labs(y) + (int)__builtin_fabs(x) + (int)__builtin_copysign(y, x) + __builtin_isascii(x) + __builtin_toascii(x); }
