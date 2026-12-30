/* Our own writing (knative-1226): a parameter of every width in every place a register gives it, the bits above its own not zero.
 * nobj-regs: body
 * nobj-mutant: raw-params
 */
long in0(int p0, unsigned p1, short p2, unsigned short p3, signed char p4, unsigned char p5) { return 1 * (long)p0 + 3 * (long)p1 + 9 * (long)p2 + 27 * (long)p3 + 81 * (long)p4 + 243 * (long)p5; }
long in1(unsigned p0, short p1, unsigned short p2, signed char p3, unsigned char p4, long p5) { return 1 * (long)p0 + 3 * (long)p1 + 9 * (long)p2 + 27 * (long)p3 + 81 * (long)p4 + 243 * (long)p5; }
long in2(short p0, unsigned short p1, signed char p2, unsigned char p3, long p4, _Bool p5) { return 1 * (long)p0 + 3 * (long)p1 + 9 * (long)p2 + 27 * (long)p3 + 81 * (long)p4 + 243 * (long)p5; }
long in3(unsigned short p0, signed char p1, unsigned char p2, long p3, _Bool p4, int *p5) { return 1 * (long)p0 + 3 * (long)p1 + 9 * (long)p2 + 27 * (long)p3 + 81 * (long)p4 + 243 * (long)p5; }
long in4(signed char p0, unsigned char p1, long p2, _Bool p3, int *p4, int p5) { return 1 * (long)p0 + 3 * (long)p1 + 9 * (long)p2 + 27 * (long)p3 + 81 * (long)p4 + 243 * (long)p5; }
long in5(unsigned char p0, long p1, _Bool p2, int *p3, int p4, unsigned p5) { return 1 * (long)p0 + 3 * (long)p1 + 9 * (long)p2 + 27 * (long)p3 + 81 * (long)p4 + 243 * (long)p5; }
long in6(long p0, _Bool p1, int *p2, int p3, unsigned p4, short p5) { return 1 * (long)p0 + 3 * (long)p1 + 9 * (long)p2 + 27 * (long)p3 + 81 * (long)p4 + 243 * (long)p5; }
long in7(_Bool p0, int *p1, int p2, unsigned p3, short p4, unsigned short p5) { return 1 * (long)p0 + 3 * (long)p1 + 9 * (long)p2 + 27 * (long)p3 + 81 * (long)p4 + 243 * (long)p5; }
long in8(int *p0, int p1, unsigned p2, short p3, unsigned short p4, signed char p5) { return 1 * (long)p0 + 3 * (long)p1 + 9 * (long)p2 + 27 * (long)p3 + 81 * (long)p4 + 243 * (long)p5; }
long later(long a, long b, long c, long d, long e, long f, int g, unsigned char h, short i) { return a + b * 2 + c * 3 + d * 4 + e * 5 + f * 6 + g * 7L + h * 8L + i * 9L; }
