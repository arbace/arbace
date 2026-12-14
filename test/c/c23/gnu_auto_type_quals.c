/* GNU C: __auto_type among qualifiers and storage classes, a type specifier as gcc reads it (kernel-demo K1). */
/* { dg-do compile } */
/* { dg-options "-std=gnu11" } */

__auto_type i = 1;
const __auto_type ci = 2;
static __auto_type si = 3U;
static const __auto_type sci = 4L;
__auto_type const ic = 5;
__auto_type volatile iv = 6;

int
f (const char *s)
{
  const __auto_type p = s;
  volatile __auto_type n = 0;
  static __auto_type calls = 0;
  __auto_type const k = (long) 7;
  register __auto_type r = n + 1;
  calls++;
  for (const __auto_type end = p + 3; p < end; )
    return *p + (int) k + r;
  return i + ci + (int) si + (int) sci + ic + iv + calls;
}
