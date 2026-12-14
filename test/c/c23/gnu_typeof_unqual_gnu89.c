/* GNU C: __typeof_unqual__ and __typeof_unqual, gcc's spellings of C23's typeof_unqual, keywords in every mode (kernel-demo K1). */
/* { dg-do compile } */
/* { dg-options "-std=gnu89" } */

const volatile int cvi = 1;
__typeof_unqual__(cvi) a;
__typeof_unqual(cvi) b;
__typeof_unqual__(const int) c;
__typeof_unqual(volatile long) d;
typedef char check_unqualified[__builtin_types_compatible_p(__typeof_unqual__(cvi), int) ? 1 : -1];
typedef char check_qualified[__builtin_types_compatible_p(__typeof__(cvi), const volatile int) ? 1 : -1];

#define READ_ONCE_TYPE(x) __typeof_unqual__(x)

int
get (const int *p)
{
  READ_ONCE_TYPE (*p) v = *(const volatile __typeof_unqual__ (*p) *) p;
  __typeof_unqual (p) q = p;
  v += 1;
  return v + *q;
}
