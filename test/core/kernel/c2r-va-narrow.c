/* va_arg of a type C's default argument promotions make undefined (C17 7.16.1.1p2: char, signed and unsigned char, short,
   unsigned short, float; gcc's build traps when it is reached), read as ci reads it (queue 864, round 15): ci's va_arg is a
   place of the type at the next 8-byte slot (build.ae's va-arg), its low bytes, so the promoted int's narrowed value, and a
   float the low 32 bits of the promoted double. c2r reads the slot VaList passes (next_arg of i32, or f64) and narrows it the
   same way: `as i8`, `as u16`, f32::from_bits of the double's low half.
   Item 423: every function translated and run as ci runs it, pinned (c2r-sample refused none of it silently):
   c2r-run: equal */
#include <stdarg.h>
#include <stdio.h>

static int narrow(int n, ...) {
  va_list ap;
  va_start(ap, n);
  char c = va_arg(ap, char);
  signed char sc = va_arg(ap, signed char);
  unsigned char uc = va_arg(ap, unsigned char);
  short s = va_arg(ap, short);
  unsigned short us = va_arg(ap, unsigned short);
  _Bool b = va_arg(ap, _Bool);
  int tail = va_arg(ap, int);
  va_end(ap);
  printf("narrow %d: %d %d %u %d %u %d %d\n", n, c, sc, uc, s, us, b, tail);
  return c + sc + uc + s + us + tail;
}

static float floats(int n, ...) {
  va_list ap;
  va_start(ap, n);
  float f = va_arg(ap, float);
  double d = va_arg(ap, double);
  float g = va_arg(ap, float);
  va_end(ap);
  printf("floats %d: %a %a %a\n", n, f, d, g);
  return f + g;
}

int main(void) {
  int r = narrow(1, 'A', -2, 300, 70000, -1, 1, 42);
  r += narrow(2, -1, 200, -3, -32769, 65537, 0, 7);
  float x = 0.1f;
  float s = floats(1, 1.0 / 3, 2.5, 1e300) + floats(2, x, -0.0, 3.0f);
  printf("sum %d %a\n", r, s);
  return 0;
}
