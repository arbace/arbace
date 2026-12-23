/* A float, a double, a long double and a _Float128 converted to _BitInt(N) of at most 64 bits: gcc converts to the type's machine
   mode, its container's (int for _BitInt(20), long for _BitInt(40)), so that every value N bits hold arrives. ci took 32 bits
   for each of them, and (_BitInt(40)) 1e10 was INT_MIN (op-corners-1223). Checks itself: the status is the number of the first
   conversion that differs, 0 none. */
static int n;
#define T(N, v) \
  { volatile float f = v; volatile double d = v; volatile long double l = v; volatile _Float128 q = v; long w = (long) d; \
    n++; if ((_BitInt(N)) d != w || (_BitInt(N)) l != w || (_BitInt(N)) q != w || (_BitInt(N)) f != (long) f) return n; \
    if (d >= 0) { n++; if ((unsigned _BitInt(N)) d != w || (unsigned _BitInt(N)) l != w || (unsigned _BitInt(N)) q != w \
                           || (unsigned _BitInt(N)) f != (long) f) return n; } }
int main(void) {
  T(5, 0.5) T(5, -13.25) T(5, 11.5) T(8, -128.5) T(12, 1000.75) T(16, -32768) T(20, -500000.5) T(31, 4e8) T(32, 2147483392.0)
  T(33, 4294967000.0) T(33, -4294967296.0) T(40, -1e10) T(40, 1e10) T(63, 5e17) T(63, -4611686018427387904.0) T(64, 9e18)
  volatile double u = 3e9, big = 1.8e19; volatile long double lu = 3e9L, lbig = 1.8e19L;
  n++; if ((unsigned _BitInt(32)) u != 3000000000u || (unsigned _BitInt(32)) lu != 3000000000u) return n;
  n++; if ((unsigned _BitInt(64)) big != 18000000000000000000u || (unsigned _BitInt(64)) lbig != 18000000000000000000u) return n;
  return 0;
}
