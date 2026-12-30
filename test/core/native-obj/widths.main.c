#include <stdio.h>
typedef long (*six)(long, long, long, long, long, long);
long in0(int, unsigned, short, unsigned short, signed char, unsigned char);
long in1(unsigned, short, unsigned short, signed char, unsigned char, long);
long in2(short, unsigned short, signed char, unsigned char, long, _Bool);
long in3(unsigned short, signed char, unsigned char, long, _Bool, int *);
long in4(signed char, unsigned char, long, _Bool, int *, int);
long in5(unsigned char, long, _Bool, int *, int, unsigned);
long in6(long, _Bool, int *, int, unsigned, short);
long in7(_Bool, int *, int, unsigned, short, unsigned short);
long in8(int *, int, unsigned, short, unsigned short, signed char);
long later(long, long, long, long, long, long, int, unsigned char, short);
int main(void) { static const six fs[] = { (six)in0, (six)in1, (six)in2, (six)in3, (six)in4, (six)in5, (six)in6, (six)in7, (six)in8 };
  static const long w[] = { 0x1234567800000001, -1, 0x7fffffff80008081, 0x55aa55aaffff7f80, 0x0fedcba987654301, 0x1111111100ff8001 };
  for (int i = 0; i < 9; i++) for (int t = 0; t < 6; t++) { long a[6]; for (int j = 0; j < 6; j++) { a[j] = w[(j + t) % 6]; if ((i + j) % 9 == 7) a[j] = (a[j] & ~255L) | (a[j] & 1); }
    printf("%ld ", fs[i](a[0], a[1], a[2], a[3], a[4], a[5])); }
  printf("%ld\n", ((long (*)(long, long, long, long, long, long, long, long, long))later)(1, 2, 3, 4, 5, 6, w[2], w[3], w[4])); return 0; }
