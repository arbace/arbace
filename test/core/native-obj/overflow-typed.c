/* The overflow builtins that name a type, with operands of another width or sign: gcc declares them with a prototype, so an operand is that type's first, a -1 given to an
   unsigned one its largest value, a long given to an int's cut; and
   the result's pointer is that type's too, whatever it was: of the other sign, void's, a short's, and the whole of the type is stored. Our own writing. */
/* nobj-mutant: overflow-as-given */
/* nobj-mutant: overflow-result-as-given */
#pragma GCC diagnostic warning "-Wincompatible-pointer-types" /* a short's: an error unless asked otherwise */
#define ALL(N, T, P, L, O) \
  int plus_##N(long a, int b, T *r) { return __builtin_##P##add##L##_overflow(a, b, r); } \
  int minus_##N(long a, signed char b, T *r) { return __builtin_##P##sub##L##_overflow(a, b, r); } \
  int times_##N(long a, unsigned b, T *r) { return __builtin_##P##mul##L##_overflow(a, b, r); } \
  int down_##N(unsigned long a, T *r) { return __builtin_##P##add##L##_overflow(a, -1, r); } \
  int turned_##N(int op, long a, int b, O *r) { return op == 0 ? __builtin_##P##add##L##_overflow(a, b, r) : op == 1 ? __builtin_##P##sub##L##_overflow(a, b, r) : __builtin_##P##mul##L##_overflow(a, b, r); } \
  int blind_##N(int op, long a, int b, void *r) { return op == 0 ? __builtin_##P##add##L##_overflow(a, b, r) : op == 1 ? __builtin_##P##sub##L##_overflow(a, b, r) : __builtin_##P##mul##L##_overflow(a, b, r); } \
  int thin_##N(int op, long a, int b, short *r) { return op == 0 ? __builtin_##P##add##L##_overflow(a, b, r) : op == 1 ? __builtin_##P##sub##L##_overflow(a, b, r) : __builtin_##P##mul##L##_overflow(a, b, r); }
#include "overflow-typed.h"
