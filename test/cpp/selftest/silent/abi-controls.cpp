// the calling convention's other paths (abi-x87-noclass's controls): __int128 arguments two integer registers each, or the stack when
// one register is left (then a later eightbyte still in a register); a long double class by value as an argument (MEMORY, byval);
// a class of two integer eightbytes returned in two registers; a class of padding alone ignored
// The .sig and .out clang++ 23's and g++ 15.2's (the queue's e.txt: the five definitions, clang naming the byval types %struct.P
// and %struct.L where the route writes their 16 bytes, [16 x i8]; both run 15 28 2.5 9 9)
#include <stdio.h>
struct L { long double x; };
struct P { long a, b; };
struct One { long a; };
struct alignas(8) Pad {};
long i3(__int128 a, __int128 b, __int128 c, P s) { return (long)(a + b + c) + s.a + s.b; }
long i5(long a, long b, long c, long d, long e, __int128 f, One s) { return a + b + c + d + e + (long)f + s.a; }
long double byl(L l) { return l.x * 2; }
P twop(long a) { return P{a, a + 1}; }
int pad(Pad, int x) { return x; }
int main() {
  printf("%ld %ld %.1Lf %ld %d\n", i3(1, 2, 3, P{4, 5}), i5(1, 2, 3, 4, 5, 6, One{7}), byl(L{1.25L}), twop(8).b, pad(Pad{}, 9));
  return 0;
}
