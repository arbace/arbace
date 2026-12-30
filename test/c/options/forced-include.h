/* kpp-1226: read by -include before forced-include.c; it enters forced-include-in.h itself. Arbace's own, EPL-1.0. */
#include "forced-include-in.h"
#ifdef FORCED_TWICE
#undef SCALE
#define SCALE 100
#endif
#define FORCED_TWICE
#ifndef PAIR
#define PAIR
typedef struct pair { short a; long b; } pair;
static inline int scaled(int x) { return x * SCALE; }
extern int count;
#endif
