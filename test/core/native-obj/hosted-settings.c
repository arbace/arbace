/* Our own writing: a static object's initializer that asks whether a number is zero, narrows a number of 16 bytes, or widens one that is no ordinary double.
 * nobj-with: --hosted
 * nobj-mutant: init-truth-cut
 * nobj-mutant: wide-truth-low
 * nobj-mutant: init-wide-high
 * nobj-mutant: init-nan-bare
 * nobj-mutant-arm64: init-truth-cut
 * nobj-mutant-arm64: wide-truth-low
 * nobj-mutant-arm64: init-wide-high
 * nobj-mutant-arm64: init-nan-bare
 */
typedef __int128 W; typedef unsigned __int128 U; typedef long double L;
_Bool on[12] = { 0.25, -0.0, 1e-40f, 0x1p-1074, 3.0L, -0.0L, 0x1p-16000L, (W) 1 << 64, (W) 0, (U) 5 << 100, __builtin_nan(""), -__builtin_inff() };
struct { _Bool a : 1, b : 1; unsigned level : 5; _Bool c; } knob = { 0.5, 0.0f, 30.9, (W) 1 << 127 };
unsigned char low[4] = { ((W) 0x1234 << 64) + 0x1ff, -(W) 2, (U) 77 << 64, 200.99 }; signed char slow = ((W) 9 << 64) + 200; unsigned short half = ((W) 1 << 90) + 0x54321;
int word = ((W) 3 << 64) - 5; unsigned uword = ((U) 3 << 64) - 5; long whole = ((W) 7 << 64) + 0x123456789abcdefL; unsigned long top = (W) -1; W both = ((U) 5 << 64) + 6; U other = -(W) 9;
L wide[9] = { __builtin_inff(), -__builtin_inf(), __builtin_nan(""), -__builtin_nanf("0x1234"), 0x1p-1074, -0x1.8p-1070, 0x1p-149f, __builtin_nan("0x4321"), 1.5 };
int asked(int i) { static const _Bool dim[4] = { 0.001, 0.0, (U) 1 << 70, -0.5f }; static const long far = ((W) 2 << 64) + 11; return dim[i & 3] * 100 + far; }
