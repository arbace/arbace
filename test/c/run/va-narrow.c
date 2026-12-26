/* ci-run verdict: exit 0. The default argument promotions turn a float into a double and leave every other floating type as it is (6.5.3.3p6): a _Float32
   and a _Float16 go through `...` in their own bytes, and va_arg reads them so. ci passed the double and read its low bytes: 0, without a word.
   Between them an argument of each other class, so that a wrong slot shows. Checks itself. */
#include <stdarg.h>
#include <stdio.h>

struct pair { _Float32 a; char b; };
static int bad;
static void want(const char *what, int ok) { if (!ok) { printf("%s\n", what); bad = 1; } }

static void take(int n, ...)
{
	va_list l, m;
	va_start(l, n);
	va_copy(m, l);
	want("_Float32", va_arg(l, _Float32) == 1.5f32);
	want("int", va_arg(l, int) == -2);
	want("_Float16", va_arg(l, _Float16) == -0.25f16);
	want("float, a double", va_arg(l, double) == 2.5);
	want("_Float64", va_arg(l, _Float64) == 3.5);
	want("_Float32x", va_arg(l, _Float32x) == 4.5);
	struct pair p = va_arg(l, struct pair);
	want("a _Float32 in a structure", p.a == 5.5f32 && p.b == 6);
	_Complex float z = va_arg(l, _Complex float);
	want("_Complex float", __real__ z == 7.5f && __imag__ z == -8.5f);
	want("a NaN", __builtin_isnan(va_arg(l, _Float32)));
	want("long double", va_arg(l, long double) == 9.5L);
	want("_Bool, an int", va_arg(l, int) == 1);
	want("char, an int", va_arg(l, int) == -7);
	want("the greatest _Float32", va_arg(l, _Float32) == 0x1.fffffep127f32);
	want("a sum", va_arg(l, _Float32) == 4.0f32);
	want("the least _Float16", va_arg(l, _Float16) == 0x1p-24f16);
	va_end(l);
	want("read again", va_arg(m, _Float32) == 1.5f32);
	va_end(m);
}

int main(void)
{
	volatile _Float32 f = 1.5f32;
	volatile _Float16 h = -0.25f16;
	volatile float d = 2.5f;
	_Bool b = 1;
	signed char c = -7;
	_Complex float z = __builtin_complex(7.5f, -8.5f);
	void (*through)(int, ...) = take;
	take(0, f, -2, h, d, (_Float64)3.5, (_Float32x)4.5, (struct pair){ 5.5f32, 6 }, z, (_Float32)__builtin_nanf(""), 9.5L, b, c, 0x1.fffffep127f32, f + 2.5f32, 0x1p-24f16);
	through(0, f, -2, h, d, (_Float64)3.5, (_Float32x)4.5, (struct pair){ 5.5f32, 6 }, z, (_Float32)__builtin_nanf(""), 9.5L, b, c, 0x1.fffffep127f32, f + 2.5f32, 0x1p-24f16);
	return bad;
}
