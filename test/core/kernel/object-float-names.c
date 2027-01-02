/* Room lent as another type, where the type is one that C23 names beside float and double: a weighbridge writes its readings into a ticket, a row of characters, and the clerk reads them as _Float64, _Float32x or _Float32. A ticket of characters may lie anywhere, one read so at the type's alignment (doc/core/SPEC.md §15.20): c2r gave it that for `double *` and not for `_Float64 *`, whose size it took for an unknown one. Beside it scales that lie less aligned than their type: each has its row in the table of such objects.
   Judged with object-float-names.main.c. Arbace's own. */
/* c2r-statics: far_ mid near */
/* c2r-text: let mut ticket: c2r_rt::Align8<[u8; 24]> = */
/* c2r-text: let mut slip: c2r_rt::Align8<[u8; 16]> = */
/* c2r-text: let mut stub: c2r_rt::Align4<[u8; 8]> = */
_Float64 near __attribute__((__aligned__(2))) = 12.5;
_Float32 far_ __attribute__((__aligned__(1))) = 0.25f;
_Float32x mid __attribute__((__aligned__(4))) = 3;
extern void weigh(void *into, int kind, int n);

double gross(int n)
{
	char ticket[24];
	weigh(ticket, 0, n);
	return ((_Float64 *)ticket)[0] - ((_Float64 *)ticket)[1] * ((_Float64 *)ticket)[2];
}
double net(int n)
{
	char slip[16];
	weigh(slip, 0, n);
	_Float32x *of = (_Float32x *)slip;
	return of[0] - of[1];
}
float tare(int n)
{
	char stub[8];
	weigh(stub, 1, n);
	return *(_Float32 *)stub + *(_Float32 *)(stub + 4);
}
double scales(double by)
{
	near += by;
	mid -= by;
	far_ *= 2;
	return near * 100 + mid * 10 + far_;
}
