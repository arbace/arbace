/* Our own writing (knative-1226; the fault kread2-1226's): the division of __int128 where no step stands behind the object's code: a divisor past 2^32 with a dividend past 2^64,
 * one past 2^64, one with all its bits; by 0 nothing stops here, as nothing does by A64's own instruction.
 * nobj-regs: body
 * nobj-no-steps-arm64: its program takes minutes a step at a time
 * nobj-no-widths: its program takes minutes a step at a time
 * nobj-mutant: wdiv-short
 */
typedef unsigned long ul; typedef __int128 w; typedef unsigned __int128 uw;
uw uq(uw a, uw b) { return a / b; } uw ur(uw a, uw b) { return a % b; } w sq(w a, w b) { return a / b; } w sr(w a, w b) { return a % b; }
ul high(ul a, ul b) { return ((uw)a << 64 | 5) / b >> 64; } ul scaled(ul a, ul b, ul c) { return (uw)a * b / c; } long both(long a, long b, long c) { w p = (w)a * b; return p / c * 3 + p % c; }
uw kept(uw a, uw b, uw *r) { uw q = a / b; *r = a - q * b; return q + (*r != a % b); }
int by_zero(uw a, int z) { uq(a, z); sr(a, z); return 1; }
