/* Our own writing: hosted-weighs.c's other side. */
#include <stdio.h>
typedef long long ll;
#define BRIDGE(name, T) void bridge_##name(T x, int *to); static void weigh_##name(T x) { int to[22]; bridge_##name(x, to); printf(#name); for (int i = 0; i < 22; i++) printf(" %d", to[i]); printf("\n"); }
#define SCALE(name, T) int scale_##name(T x);
BRIDGE(float, float) BRIDGE(double, double) BRIDGE(ldouble, long double)
SCALE(float, float) SCALE(double, double) SCALE(ldouble, long double) SCALE(ll, ll) SCALE(wide, __int128) SCALE(uint, unsigned)
int half(double); extern const int marks[6];
int main(void)
{
	static const double loads[] = { 2.5, -2.5, 0.0, -0.0, 1e300, -1e300, 3.0e38, 1e-310 }; volatile double none = 0;
	/* (each holds a whole number that every parameter's type has) */
	weigh_float(6.75f); weigh_float(4096.5f); weigh_double(40.9); weigh_double(30001.25); weigh_ldouble(129.5L);
	for (int i = 0; i < 8; i++) printf("%x %x %x ", scale_float(i < 4 ? loads[i] : i), scale_double(loads[i]), scale_ldouble(loads[i]));
	printf("%x %x %x\n", scale_double(1 / none), scale_float(-1 / none), scale_ldouble(none / none) & 0x7f);
	printf("%x %x %x %x %x\n", scale_ll(-2), scale_ll(2), scale_wide(-((__int128) 1 << 100)), scale_wide((__int128) 1 << 100), scale_uint(-1));
	printf("%d %d %d\n", half(0.5), half(1.5), half(-0.5));
	for (int i = 0; i < 6; i++) printf("%d ", marks[i]);
	printf("\n");
	return 0;
}
