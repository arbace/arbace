/* A type name that ends in a star among the arguments of C23's attributes, read as the expression it stands in: a harbour's ropes, `buoy` a type
   of 2 bytes. Each assertion is gcc 15.2.0's answer, on aarch64; the numbers are the same on x86-64. Own code. */
typedef short buoy;
struct pier;
#define SAME(a, b) _Static_assert ((a) == (b), "")

int moored (void) { int rope [[gnu::aligned (2 * sizeof (buoy *))]] = 1; SAME (_Alignof (rope), 16); return rope; }
int chained (void) { int links [[gnu::aligned (sizeof (struct pier *) * sizeof (unsigned long const **))]] = 2; SAME (_Alignof (links), 64); return links; }
int chosen (void) { int knot [[gnu::aligned (_Generic ((char *) 0, char *: 32, default: 8))]] = 3; SAME (_Alignof (knot), 32); return knot; }
int counted (void) { int floats [[gnu::vector_size (sizeof ((buoy *) 0) * 2)]] = { 4 }; SAME (sizeof (floats), 16); return floats[0]; }
int alike (void) { int bollard [[gnu::aligned (__builtin_types_compatible_p (buoy *, short *) ? 64 : 8)]] = 7; SAME (_Alignof (bollard), 64); return bollard; }

/* and an attribute nobody knows may have any words */
int ignored (void) { int shell [[gnu::unheard_of (buoy *)]] = 5, sand [[gnu::unheard_of ((int *), +)]] = 6; return shell + sand; }
