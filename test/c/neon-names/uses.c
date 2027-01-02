/* The types that gcc's compiler itself declares on aarch64, used as a header of vector functions uses them: a sound desk's faders over eight
   samples at a time. Own code. */
typedef __Int16x4_t half_row;
typedef __Int16x8_t row;
typedef __Uint8x16_t bytes16;
typedef __Float32x4_t gains;
typedef __mfp8 tiny;
typedef __Poly64_t key64;
typedef __builtin_aarch64_simd_hi sample;
typedef struct { row lane[2]; } stereo;
typedef struct { __Mfloat8x8_t a, b; } tiny_pair;

/* (a fader pair is a name until the line below makes it a type, of two rows) */
struct pair { int int16x8x2_t; };
#pragma GCC aarch64 "arm_neon.h"

#pragma GCC push_options
#pragma GCC target ("+nothing+simd")

__extension__ extern __inline row
__attribute__ ((__always_inline__, __gnu_inline__, __artificial__))
fade (row in, row by)
{
  return in - __builtin_aarch64_sqdmulhv8hi (in, by);
}

__extension__ static __inline __attribute__ ((__always_inline__)) half_row
corners (row in)
{
  return (half_row) __builtin_shufflevector (in, in, 0, 3, 4, 7);
}

#pragma GCC pop_options

static const row centre = { 16384, 16384, 16384, 16384, 16384, 16384, 16384, 16384 };

stereo desk (row in, sample left, sample right)
{
  const row l = (row) { left, left, left, left, left, left, left, left };
  const row r = { right, right, right, right, right, right, right, right };
  return (stereo) { { fade (in, l), fade (in, r) + (in & centre) } };
}

bytes16 meter (row in)
{
  __Uint16x8_t loud = (__Uint16x8_t) (in < (row) { 0 });
  __extension__ __auto_type seen = (bytes16) loud;
  return seen ^ (bytes16) __builtin_aarch64_absv8hi (in);
}

int peak (const row *in, unsigned long n)
{
  half_row best = corners (*in);
  __Int32x4_t wide = __builtin_convertvector (best, __Int32x4_t);
  for (unsigned long i = 1; i < n; i++)
    {
      __Int32x4_t next = __builtin_convertvector (corners (in[i]), __Int32x4_t);
      __Int32x4_t more = next > wide;
      wide = (next & more) | (wide & ~more);
    }
  int top = wide[0];
  for (int lane = 1; lane < 4; lane++)
    if (wide[lane] > top)
      top = wide[lane];
  return top;
}

gains curve (gains g, __Float32x2_t ends)
{
  return g * (gains) { ends[0], 1.0f, 1.0f, ends[1] } + (gains) (__Int32x4_t) { -1, 0, 0, -1 };
}

key64 tag (const void *p) { return *(const __Poly64_t *) p; }
unsigned long room (void) { return sizeof (tiny_pair) + sizeof (tiny) + _Alignof (__Float64x2_t) + sizeof (key64 *); }
int same_row (void) { return _Generic (centre, row: 1, default: 0) + __builtin_types_compatible_p (__Int16x8_t, row); }
int16x8x2_t both (row in) { int16x8x2_t r = { { in, -in } }; return r; }
row second (int16x8x2_t *const at, const int8x8x4_t spare) { int16x8x2_t (now) = *at; (void) spare; return now.val[1]; }
