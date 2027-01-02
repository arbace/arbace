/* The byte of a builtin fill given as a floating value (doc/core/SPEC.md §15.42): C makes it an int first, then an unsigned char. A double's conversion went by an int anyway; a long
   double's to a byte is x87's to 16 bits, which has no 70000, so the fill was 0 and not 112.
   Judged with object-fill-byte.main.c. Arbace's own. */
/* c2r-mutant: fill-straight */
void known(unsigned char *a) { __builtin_memset(a, -3.0, 8); __builtin_memset(a + 8, 70000.0L, 8); __builtin_memset(a + 16, -3.5f, 8); }
void held(unsigned char *a, double d) { __builtin_memset(a, d, 8); }
void held_short(unsigned char *a, float d) { __builtin_memset(a, d, 8); }
void held_long(unsigned char *a, int n) { long double d = n; __builtin_memset(a, d, 8); }
int left(unsigned char *a, int n) { long double d = n; return *(unsigned char *)__builtin_memset(a, d, 3) + a[2]; }
