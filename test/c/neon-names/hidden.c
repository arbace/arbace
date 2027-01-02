/* On aarch64 these names are types of the compiler's own, declared before the first line, and no keywords: a block, a parameter list, a
   structure or a label may have one of its own, and after it the type is back. A ferry's loading, written with them on purpose. Own code. */
typedef __Int32x4_t lanes;

struct deck { int __Int8x8_t; __Int8x8_t marks; };

int weigh (int __Uint8x8_t, int cars)
{
  return __Uint8x8_t * cars;
}

__Uint8x8_t last_marks;

int load (struct deck *d, int cars)
{
  __Int32x4_t sum = { cars, 1, 2, 3 };
  int total = 0;
  {
    int __Int32x4_t = cars + 1;
    total += (__Int32x4_t) - 2;
    total += sizeof (__Int32x4_t) == sizeof (int);
  }
  sum = (__Int32x4_t) - sum;
  {
    typedef short __Int32x4_t;
    __Int32x4_t tickets = (__Int32x4_t) 70000;
    total += tickets;
  }
  {
    enum { __Poly8_t = 4, ramps };
    total += __Poly8_t * ramps;
  }
  if (total > 90)
    goto __Float64x2_t;
  for (int __Int16x8_t = 0; __Int16x8_t < 3; __Int16x8_t++)
    total += __Int16x8_t;
  __Int16x8_t pairs = { 1, 2 };
  total += pairs[1] + d->__Int8x8_t + d->marks[2];
__Float64x2_t:
  return total + sum[0] + sizeof (__Int32x4_t) + sizeof (lanes) + weigh (2, cars);
}
