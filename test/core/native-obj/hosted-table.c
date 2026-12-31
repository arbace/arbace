/* Our own writing: tables of many numbers, whose stores are made one copy: every width, signs, rows and structures with room between their members, numbers beside addresses, strings and
 * bit-fields, elements named out of turn and twice.
 * nobj-with: --hosted
 * nobj-regs: body
 * nobj-mutant: run-short
 * nobj-mutant-arm64: run-short
 */
#define T4(x) x, (x) + 1, (x) * 3, -(x)
#define T16(x) T4(x), T4((x) + 5), T4((x) * 7), T4((x) - 9)
#define T64(x) T16(x), T16((x) + 100), T16((x) * 11), T16((x) - 77)
const signed char bytes[] = { T64(3) }; const unsigned short words[2][70] = { { T64(500) }, { 1, T64(9), 2 } }; int ints[80] = { T64(70000), [70] = 5 }; const unsigned long longs[] = { T64(0x123456789abcul) };
const double doubles[] = { T64(0.1), -0.0, 1e300, 0 }; const float floats[] = { T64(0.5f) }; const _Bool flags[64] = { T64(1) }; unsigned long long mixed[64] = { T16(1), T16('a'), T16(3u), T16(1 << 30) };
struct room { char c; int i; short s; } rooms[40] = { { 1, 2, 3 }, { T4(1), }, [4] = { 5, 6, 7 }, { 8, 9, 10 }, { 11, 12, 13 }, { 14, 15, 16 }, { 17, 18, 19 }, { 20, 21, 22 }, { 23, 24, 25 }, { 26, 27, 28 }, { 29, 30, 31 }, { 32, 33, 34 }, { 35, 36, 37 }, { 38, 39, 40 } };
struct far { long a; char gap[100]; long b; } fars[20] = { { 1, { 0 }, 2 }, { 3, "x", 4 } };
struct at { int n[40]; const int *p; int m[40]; } at = { { T16(1), T16(2) }, &ints[3], { T16(3), T16(4), 5 } };
struct bits { int n[34]; unsigned a : 3, b : 7; int m[34]; } bits = { { T16(1), T16(2), 1, 2 }, 5, 99, { T16(3), T16(4), 3, 4 } };
struct named { int n[36]; char name[12]; int m[36]; } named = { { T16(1), T16(2), 1, 2, 3, 4 }, "a name", { T16(3), T16(4), 5, 6, 7, 8 } };
/* back over what is written, and a place left out before it is written */
int turns[100] = { T64(10), [80] = 1, 2, 3, [75] = 4, 5, [2] = 6, 7, [90] = 8, [66] = 9, [88] = 10, [0] = 11 };
int back[120] = { [60] = T16(1), T16(2), T16(3), [10] = T16(4), T16(5), T16(6), [40] = 1 }, twice[70] = { T64(1), [1] = T64(2) }, spread[200] = { [0 ... 150] = 7, [20 ... 60] = 8, [199] = 9 };
static const int own[] = { T64(4) }; int one_of(int i) { static const short in[] = { T64(6), T16(7) }; return own[i] + in[i + 3]; }
