/* On x86-64 gcc has no type of these names, so each is a name like any other: a count of parcels by size, written with them on purpose.
   (-std=gnu89: `__Poly8_t (sizes[i])` below calls a function that no line has declared yet; where the name is a type, the same words
   declare a variable.) Read for aarch64 it is another program, which gcc refuses there. Own code. */
struct shelf { int __mfp8; struct shelf *__Int8x8_t; };

static int __Int8x8_t = 3;
int __Uint8x16_t (int __Float32x4_t) { return __Float32x4_t * __Int8x8_t; }
enum shape { __Poly64_t = 5, tall };
unsigned char __SVBool_t = 1;
typedef unsigned short __Int16x4_t;
__Int16x4_t widest = 9;
int hits;

int count_parcels (const int *sizes, int n)
{
  int i, small = 0;
  for (i = 0; i < n; i++)
    {
      __Poly8_t (sizes[i]);
      if (sizes[i] < __Poly64_t) small += (__Int8x8_t) - 1;
      if (sizes[i] > widest) goto __Poly128_t;
    }
  return small + hits;
__Poly128_t:
  return -__Uint8x16_t (i);
}

int __Poly8_t (int size) { hits += size & 1; return hits; }

int tallest (struct shelf *s)
{
  int top = s->__mfp8;
  while ((s = s->__Int8x8_t)) if (s->__mfp8 > top) top = s->__mfp8 + __SVBool_t;
  return top;
}
