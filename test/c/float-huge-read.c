/* Floating constants past every floating type's range (c-float-huge-1224, doc/c/SPEC.md §8.3), read by test/c/float-huge-read.bash. */
long double a = 0x1p4294967297L, b = 1e3000000000L, c = -0x1p-1000000000L, z = 0x0p99999999999L;
double d = 1e3000000000, e = 0x1p100000;
float f = 0x1p4294967297f;
_Float128 q = 1e-3000000000F128;
long double w = 0x0.0000000000000000000000000000000000000000000000000000000000000000000000000000001p600L, x = 1e5000L, y = 0x1.8p3L;
