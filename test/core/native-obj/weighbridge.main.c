/* Our own writing: weighbridge.c's other side. */
#include <stdio.h>
typedef long long ll; struct cart { int left : 5; unsigned right : 6; ll far : 40; }; enum load { crate = 6, barrel = 11 };
#define BRIDGE(name, T) void bridge_##name(T x, int *to); static void weigh_##name(T x) { int to[22]; bridge_##name(x, to); printf(#name); for (int i = 0; i < 22; i++) printf(" %d", to[i]); printf("\n"); }
BRIDGE(schar, signed char) BRIDGE(uchar, unsigned char) BRIDGE(short, short) BRIDGE(ushort, unsigned short) BRIDGE(int, int) BRIDGE(uint, unsigned) BRIDGE(long, long) BRIDGE(ulong, unsigned long)
BRIDGE(ll, ll) BRIDGE(wide, __int128) BRIDGE(uwide, unsigned __int128) BRIDGE(bool, _Bool) BRIDGE(load, enum load)
int fields(const struct cart *), once(signed char *, int *);
int main(void)
{
	struct cart cart = { -7, 41, -(1ll << 36) + 3 }; signed char load[] = { -3, 77 }; int n = 4;
	weigh_schar(-3); weigh_schar(100); weigh_uchar(200); weigh_short(-1234); weigh_ushort(60000); weigh_int(-78); weigh_int(4097); weigh_uint(4000000000u);
	/* (none whose low half is 0: __builtin_clz of these means nothing) */
	weigh_long(-(1l << 34) - 5); weigh_long((1l << 33) + 3); weigh_ulong(0xf000000000000001ul); weigh_ll(0x1234567890ll); weigh_wide(((__int128) 9 << 64) + 12); weigh_wide(-12345678901234567);
	weigh_uwide(((unsigned __int128) 5 << 90) + 1025); weigh_bool(1); weigh_load(barrel);
	printf("%d ", fields(&cart)); printf("%d ", once(load, &n)); printf("%d\n", n);
	return 0;
}
