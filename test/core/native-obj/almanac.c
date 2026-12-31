/* Our own writing (rv-a64-native-1230): a function of more than 4,096 values, each with a place of its own until the frame is laid, where two values that
 * never meet have one. The places' first numbers are past a load's reach (32,760 bytes on arm64), the frame's are not: it was refused, and where the value
 * stood behind a label the refusal said "a jump to the label N not in the unit". An almanac reckons a season of days, line by line.
 * nobj-regs: body
 * nobj-mutant-arm64: slot-cut
 */
long tide(long);
#define DAY(k) a += b * k ^ c; if (a & k) goto noon##k; b = tide(b + k) - (a >> 3); noon##k: c ^= a + (b << (k & 7)) + d[(a ^ k) & 7];
#define WEEK(k) DAY(k##1) DAY(k##2) DAY(k##3) DAY(k##4) DAY(k##5) DAY(k##6) DAY(k##7)
#define MONTH(k) WEEK(k##1) WEEK(k##2) WEEK(k##3) WEEK(k##4) switch (c & 3) { case 0: d[a & 7] = b; break; case 1: a -= d[b & 7]; case 2: b ^= c; }
long season(long a, long b, long c, long *d) {
  MONTH(1) MONTH(2) MONTH(3) MONTH(4) MONTH(5) MONTH(6) MONTH(7) return a + b * 3 + c * 5;
}
