/* ci-run verdict: exit 0. 150 random records, structures and unions of bit-fields and plain members, some packed or aligned themselves or
   member by member, under #pragma pack(1), (2), (4), (8) or none: of each its size and alignment, and every named member's bytes and value
   when set to -1, hashed; the numbers are gcc 15.2's. Before c-silent-2-1223 ci lost the top bits of
   a bit-field that crosses its unit under #pragma pack (`int a:28; unsigned long f:47` under pack(4) kept 44), did not align a record by its
   packed bit-fields' types under #pragma pack, and cut a zero-width bit-field's own aligned to the pack. Prints the records that differ. The members were
   drawn by test/c/run/README's rule (seed 1223); GEN's table is remade by printing g. */
#include <stdio.h>
#include <string.h>

#define A(n) __attribute__((aligned(n)))
#define P __attribute__((packed))
/* a record's size, its alignment, and for each named member its bytes set to -1 and the value read back, hashed (FNV-1a) */
static unsigned h;
static void in(const void *p, unsigned long k) { const unsigned char *b = p; while (k--) h = (h ^ *b++) * 16777619u; }
#define F(i) { memset(&s, 0, sizeof s); s.f##i = -1; unsigned long v = s.f##i; in(&s, sizeof s); in(&v, 8); }
#define R(n, kind, at, members, names) kind r##n { members } at; \
  static unsigned t##n(void) { kind r##n s; unsigned long z[2] = {sizeof s, _Alignof(kind r##n)}; h = 2166136261u; in(z, 16); names return h; }
#pragma pack()
R(0, union, , char f0 : 1;, F(0))
R(1, struct, P, int : 0; short f1; _Bool f2 : 1 A(8); long long : 0; short f4 : 16 A(4); _Bool : 0;, F(1) F(2) F(4))
R(2, struct, , _Bool f0; long f1 : 47; long : 50 A(1);, F(0) F(1))
R(3, struct, , int f0 : 16; char f1; char f2 A(16);, F(0) F(1) F(2))
R(4, struct, , int f0 : 20 A(4); unsigned char f1;, F(0) F(1))
R(5, struct, A(16), int : 0; long long f1 : 18 A(2); unsigned char f2; long f3 : 33;, F(1) F(2) F(3))
R(6, struct, , short f0 : 2 A(2) P; _Bool f1 : 1 A(2); long f2; int f3 : 12;, F(0) F(1) F(2) F(3))
R(7, union, , short f0 : 11; unsigned char f1 : 5; int : 0; unsigned char f3 : 1 P; short f4 : 14; _Bool f5 : 1;, F(0) F(1) F(3) F(4) F(5))
R(8, struct, , long long f0 : 61 A(16);, F(0))
R(9, union, , int : 7; long f1 : 12; _Bool f2 : 1 P; long : 22; long long : 0; int f5;, F(1) F(2) F(5))
R(10, union, , _Bool f0 : 1; long f1 : 25; char f2 : 7; int f3 : 3 P;, F(0) F(1) F(2) F(3))
R(11, union, , long f0; long long f1 : 22 A(16); _Bool f2 : 1;, F(0) F(1) F(2))
R(12, struct, A(1), _Bool : 0 A(8); long long : 0 A(8); char f0;, F(0))
R(13, struct, A(1), long : 55; short f1; char : 0; long f3 : 4 A(2); long long f4 : 47; long : 0 A(16);, F(1) F(3) F(4))
R(14, struct, , long long f0 : 61 P; long f1 : 42; long f2 : 45; long f3 : 51 A(1);, F(0) F(1) F(2) F(3))
R(15, struct, , short : 0; short f1 : 16 P; char f2 : 2; long long f3 : 60;, F(1) F(2) F(3))
R(16, struct, P, char f0 : 5 A(16);, F(0))
R(17, struct, P, long long f0 : 54; _Bool f1;, F(0) F(1))
R(18, struct, A(8), char f0 : 5; long f1 : 22; unsigned char f2;, F(0) F(1) F(2))
R(19, struct, P, short : 7 A(4); long long f1 A(8); unsigned char : 0; int f3 A(4);, F(1) F(3))
R(20, struct, A(8), char f0 A(2); long long f1 : 33; _Bool f2 : 1; int f3 : 19;, F(0) F(1) F(2) F(3))
R(21, struct, , _Bool f0 : 1; int f1; long long f2; char f3 A(1) P;, F(0) F(1) F(2) F(3))
R(22, struct, P, long f0 : 44 A(1) P; short f1; int f2 A(1); int : 31 A(4);, F(0) F(1) F(2))
R(23, struct, A(2), int f0 : 29; unsigned char f1; int f2 : 28;, F(0) F(1) F(2))
R(24, struct, , short f0 : 16; _Bool : 0 A(2) P; char f2 : 4;, F(0) F(2))
R(25, struct, P, int f0 A(16); long f1; unsigned char f2 A(4); long long f3 : 53; int : 28;, F(0) F(1) F(2) F(3))
R(26, union, , unsigned char f0 : 4;, F(0))
R(27, struct, A(8), _Bool f0 : 1; long f1 : 60;, F(0) F(1))
R(28, union, , long long f0 : 27 A(8); unsigned char f1 P; char f2 : 3 A(1);, F(0) F(1) F(2))
R(29, struct, , _Bool f0 P; unsigned char f1 : 6; long long f2; char : 5; short f4 : 7;, F(0) F(1) F(2) F(4))
R(30, struct, , short : 2 A(1); char f1; char f2 : 6; char f3; long long f4;, F(1) F(2) F(3) F(4))
R(31, struct, , long long f0 : 32; long long : 0; unsigned char f2 : 7; char f3 A(8); char f4 : 3;, F(0) F(2) F(3) F(4))
R(32, struct, , short : 0; char f0;, F(0))
R(33, union, , unsigned char f0 : 1 A(8); int f1;, F(0) F(1))
R(34, struct, , unsigned char f0 : 2; long f1 : 42 A(2);, F(0) F(1))
R(35, struct, P, char f0; char f1; _Bool f2 A(1) P; unsigned char f3; long long f4 : 57; long long : 50;, F(0) F(1) F(2) F(3) F(4))
R(36, union, , long long f0 : 62; _Bool f1 A(8); long f2 : 45; long long : 0;, F(0) F(1) F(2))
R(37, struct, P, int f0 : 10; short f1;, F(0) F(1))
R(38, struct, , long : 0; long long f1 : 14; short : 15 A(8); int : 13 A(4); unsigned char f4 : 4 A(1) P; char f5 : 1;, F(1) F(4) F(5))
R(39, union, , _Bool f0 : 1;, F(0))
R(40, struct, , char f0;, F(0))
R(41, struct, , long f0 : 29; unsigned char f1 : 4 A(2); unsigned char f2 : 4; _Bool f3 : 1 A(4); unsigned char f4;, F(0) F(1) F(2) F(3) F(4))
R(42, struct, A(1), _Bool f0; long f1; long : 0; unsigned char f3; short f4 : 14;, F(0) F(1) F(3) F(4))
R(43, struct, , long long f0 : 61 A(8); long f1 : 5; int f2; unsigned char f3 : 5 A(1); unsigned char f4 : 4; short f5 : 8;, F(0) F(1) F(2) F(3) F(4) F(5))
R(44, struct, , _Bool f0 : 1; short : 0 A(8); long : 0 A(1);, F(0))
R(45, struct, , unsigned char f0 : 3; long long : 34; _Bool : 1; long f3; int f4 : 22; short f5 : 2 A(8);, F(0) F(3) F(4) F(5))
R(46, struct, A(16), short f0 A(4); unsigned char f1 : 8 A(4); short f2 : 7; char f3 : 3 P; unsigned char : 0 P;, F(0) F(1) F(2) F(3))
R(47, struct, , _Bool f0 A(2);, F(0))
#pragma pack(1)
R(48, struct, , long : 41; long f1 : 33; long f2 : 27; long : 0; long f4 A(8); char : 1 P;, F(1) F(2) F(4))
R(49, struct, , long : 0 P; int f1 : 4; long long f2 : 27 A(4); char f3 : 3;, F(1) F(2) F(3))
R(50, struct, , unsigned char : 1; int f1 : 21 A(8) P; int f2; int : 10;, F(1) F(2))
R(51, struct, , long f0 : 57 A(2); short f1 : 3 A(1) P; int : 15 P;, F(0) F(1))
R(52, struct, A(4), long long f0 : 34 A(2) P; int f1 : 24 P; char f2; int f3 : 14 A(1); short : 6; long f5 : 3 A(16);, F(0) F(1) F(2) F(3) F(5))
R(53, struct, , long long f0 : 31; short f1 : 7 A(1); int f2 : 7;, F(0) F(1) F(2))
R(54, struct, P, long f0 : 35 P;, F(0))
R(55, struct, P, short : 0; long long f1 A(1); int f2 : 12; _Bool f3 A(2); long long f4 : 32; unsigned char f5 P;, F(1) F(2) F(3) F(4) F(5))
R(56, struct, , long long f0 : 56; long f1 : 40; long : 62 A(16); short f3 : 13; short f4 : 15; _Bool f5;, F(0) F(1) F(3) F(4) F(5))
R(57, struct, , int f0 : 28; unsigned char f1 A(16) P; int f2 A(4); _Bool : 0; _Bool f4; _Bool f5 : 1;, F(0) F(1) F(2) F(4) F(5))
R(58, struct, A(8), long long : 25; int f1 : 23 A(1);, F(1))
R(59, struct, , long long f0 : 31; char : 0 A(4); int f2 : 11 P; unsigned char f3 : 3; unsigned char f4 : 1 A(1);, F(0) F(2) F(3) F(4))
R(60, struct, , int f0 : 14 P; unsigned char f1 : 1;, F(0) F(1))
R(61, struct, P, long long : 16 A(8) P; char f0;, F(0))
R(62, struct, , long long f0; unsigned char f1 : 3; long long : 0 A(2);, F(0) F(1))
R(63, union, P, long f0 : 40 A(4);, F(0))
R(64, struct, , unsigned char f0 : 1; long f1 : 46; unsigned char : 0; short f3 : 11 A(8); long long f4; unsigned char f5;, F(0) F(1) F(3) F(4) F(5))
R(65, struct, A(4), unsigned char f0 : 8 A(2); short f1 : 16 A(16); long f2 : 34;, F(0) F(1) F(2))
R(66, struct, P, long : 0 A(8) P; short : 7 P; short f2; long f3 : 62; _Bool : 0 A(2); int f5 : 16;, F(2) F(3) F(5))
R(67, struct, P, short : 7 A(8); long f1; _Bool f2 : 1; long long : 0 A(4); int f4 : 23; int : 18;, F(1) F(2) F(4))
R(68, struct, A(4) P, int f0 : 23 A(1); short f1 : 1 A(4);, F(0) F(1))
R(69, struct, , int f0 : 9 A(16); short f1 A(2);, F(0) F(1))
R(70, struct, , long f0 : 36; unsigned char f1 : 5 A(8); short f2 : 16 P; char : 2; long long f4 A(4); long f5 P;, F(0) F(1) F(2) F(4) F(5))
R(71, struct, , short : 0; short f1 : 14; unsigned char f2 : 1; long f3 : 10;, F(1) F(2) F(3))
#pragma pack(2)
R(72, struct, A(2), char f0 : 6; long long f1 : 37; unsigned char f2 : 6; short f3 : 12 A(16); int f4 A(4); short : 8 A(1);, F(0) F(1) F(2) F(3) F(4))
R(73, union, , unsigned char : 0; unsigned char f1 : 6; char : 0; int f3;, F(1) F(3))
R(74, struct, P, int f0 : 11; unsigned char f1 : 8 A(8) P; short f2; short f3 : 8 A(1); long long f4 : 43; short f5 A(8);, F(0) F(1) F(2) F(3) F(4) F(5))
R(75, struct, A(16), long long f0 : 17 A(4); char : 0;, F(0))
R(76, struct, , int f0 : 30 P; long long f1 : 2; long long f2 : 21 A(4); char : 0; unsigned char f4 : 7; long f5;, F(0) F(1) F(2) F(4) F(5))
R(77, struct, , long long f0 : 19; short f1 : 4 A(8); _Bool f2; char f3 A(4); short f4; int f5 : 4;, F(0) F(1) F(2) F(3) F(4) F(5))
R(78, struct, , _Bool f0 : 1 A(8); unsigned char : 0; long long f2;, F(0) F(2))
R(79, struct, , long long : 9; char : 6; char f0;, F(0))
R(80, struct, , int f0 : 12; int f1; short : 0; long long f3 : 37 A(1); short f4 : 16 A(4);, F(0) F(1) F(3) F(4))
R(81, struct, , unsigned char f0;, F(0))
R(82, struct, , short : 14; _Bool f1 : 1 P; long f2 : 46;, F(1) F(2))
R(83, struct, , short : 3 A(16); unsigned char : 1 A(4) P; _Bool f2; long long f3 P;, F(2) F(3))
R(84, struct, A(8), long long f0; short f1 A(16); char f2 A(16) P; int f3 : 3 A(1);, F(0) F(1) F(2) F(3))
R(85, struct, , long long f0; char f1 : 4 A(8); _Bool f2 : 1;, F(0) F(1) F(2))
R(86, struct, , char f0 A(4); _Bool f1 : 1 A(4);, F(0) F(1))
R(87, union, , unsigned char f0 : 8; short : 0; char f2 A(1);, F(0) F(2))
R(88, struct, , int f0; long f1 : 17 A(4); _Bool f2 : 1; long long f3 : 49 A(16);, F(0) F(1) F(2) F(3))
R(89, struct, , long f0 : 29; unsigned char : 0 A(4); long long f2; long f3 : 2; _Bool f4 : 1 A(16);, F(0) F(2) F(3) F(4))
R(90, struct, , char f0 : 7; short f1 : 3; long long f2 : 28;, F(0) F(1) F(2))
R(91, struct, P, _Bool f0 : 1 A(16) P; char f1 : 6; _Bool f2 : 1 A(16); long long f3 A(2); char f4 : 2; long long f5 : 23 A(1);, F(0) F(1) F(2) F(3) F(4) F(5))
R(92, struct, , long long f0 : 1; short f1 : 14 A(1); int f2 : 22; long f3 : 22 A(8); int : 14; short f5;, F(0) F(1) F(2) F(3) F(5))
R(93, struct, , char f0 : 8; short : 0; long : 0 A(16); unsigned char f3 : 7;, F(0) F(3))
R(94, struct, P, unsigned char f0; char : 4;, F(0))
R(95, union, , unsigned char f0 : 5; long f1 : 24; unsigned char f2; int : 0 A(8); short f4 : 2;, F(0) F(1) F(2) F(4))
R(96, struct, , long long f0 : 64 A(1) P; short f1 : 16; unsigned char f2 : 7; short f3;, F(0) F(1) F(2) F(3))
R(97, struct, , _Bool f0 : 1; short f1 : 8 A(16);, F(0) F(1))
R(98, struct, P, long long f0 : 24 A(16); int : 0 A(4); char f2 : 3 A(8); unsigned char f3 : 7;, F(0) F(2) F(3))
R(99, struct, A(8), int : 0; long f1 : 46 P; _Bool f2;, F(1) F(2))
R(100, struct, , short f0 : 16;, F(0))
R(101, struct, , char f0 : 5;, F(0))
R(102, struct, , unsigned char f0;, F(0))
R(103, union, , long long f0 : 12 P; unsigned char f1 : 6 A(1) P; char f2 : 8; unsigned char f3 : 8 A(1); char f4 : 4;, F(0) F(1) F(2) F(3) F(4))
R(104, struct, , char f0 : 8 A(4);, F(0))
R(105, union, P, _Bool : 0; long long f1; unsigned char f2; unsigned char f3 : 5 A(8); int : 7; short : 6 A(16);, F(1) F(2) F(3))
#pragma pack(4)
R(106, struct, A(2), int f0 A(8) P; _Bool f1 : 1; int : 0 A(8); _Bool f3 : 1 P; long f4 : 25; short f5;, F(0) F(1) F(3) F(4) F(5))
R(107, struct, , _Bool f0; char : 7 A(4); short : 14; int : 0; short f4;, F(0) F(4))
R(108, struct, , short : 14; long f1 A(16); int f2 : 23; int : 21 A(2);, F(1) F(2))
R(109, struct, , unsigned char f0; int : 0; unsigned char f2 : 2;, F(0) F(2))
R(110, struct, P, int f0 : 25; long f1 A(2);, F(0) F(1))
R(111, struct, , char f0 : 6; long long f1 : 18;, F(0) F(1))
R(112, union, P, _Bool f0 P;, F(0))
R(113, union, , char f0 : 5 A(8); char f1 : 1;, F(0) F(1))
R(114, struct, A(2), long long f0 : 4; short f1 : 9; short f2 : 12 A(1);, F(0) F(1) F(2))
R(115, struct, , long long f0 : 62; char f1 : 5; short f2 : 11; char f3 P;, F(0) F(1) F(2) F(3))
R(116, struct, , short f0 : 11 P; unsigned char : 0 A(4); long long f2 : 36; unsigned char f3 : 8 A(8); int f4 : 31 A(1); long long f5 : 6 A(8);, F(0) F(2) F(3) F(4) F(5))
R(117, union, , short f0 : 3; long : 0; char : 6 P; char f3 : 8; long long f4 : 55; short f5 A(8);, F(0) F(3) F(4) F(5))
R(118, struct, , int f0 : 4 A(16); char : 0;, F(0))
R(119, struct, , _Bool f0 : 1; long f1;, F(0) F(1))
R(120, struct, , unsigned char f0 A(4); long f1 A(1); long f2; long f3 : 22 P; char f4; unsigned char f5 P;, F(0) F(1) F(2) F(3) F(4) F(5))
R(121, struct, P, long f0 : 25; char f1 : 8;, F(0) F(1))
R(122, struct, , _Bool f0; int : 19; long f2 : 52 A(8); char f3; long f4;, F(0) F(2) F(3) F(4))
R(123, struct, , unsigned char : 0; unsigned char f1 : 3 A(8); long : 0; long long : 0 A(2); long long f4 A(1);, F(1) F(4))
R(124, union, , short f0 A(8); _Bool f1 : 1 A(8); _Bool : 1 A(16); int : 27 A(2); _Bool f4 : 1;, F(0) F(1) F(4))
R(125, struct, , long long f0 : 14; unsigned char f1 : 6; int f2 A(4); long long f3 : 11; long long f4 P;, F(0) F(1) F(2) F(3) F(4))
R(126, struct, , char f0 : 4; char : 6; char f2 : 4; long f3 : 44; long : 9 A(8); char f5 : 6;, F(0) F(2) F(3) F(5))
#pragma pack(8)
R(127, struct, P, short f0 : 9; char f1 : 2 P; long f2 : 54 P; short f3 : 12;, F(0) F(1) F(2) F(3))
R(128, struct, , int f0; unsigned char f1 : 3; char f2 : 7;, F(0) F(1) F(2))
R(129, struct, , long : 26; char f1 : 7;, F(1))
R(130, struct, , char f0 A(1); unsigned char f1; long long f2; _Bool : 1 A(16); char f4 : 2; long long f5 : 21;, F(0) F(1) F(2) F(4) F(5))
R(131, union, P, unsigned char f0 A(8); int f1 : 17; long f2 : 26; int f3 : 14 A(8) P;, F(0) F(1) F(2) F(3))
R(132, struct, , long long f0 : 6 A(16); _Bool f1 : 1 A(1); char f2 : 1 A(1); int f3 A(1); int : 0 A(2); int : 0;, F(0) F(1) F(2) F(3))
R(133, union, , _Bool f0; unsigned char f1; int : 0; char f3 A(4); short f4;, F(0) F(1) F(3) F(4))
R(134, struct, , long f0 : 35; long f1 : 52 A(16); short : 0; short f3 : 13;, F(0) F(1) F(3))
R(135, struct, , int : 0; long f1 : 46; short f2 : 5; long long f3 A(2);, F(1) F(2) F(3))
R(136, struct, , char : 1 P; long long f1 : 48;, F(1))
R(137, struct, P, _Bool : 1 A(1); char f0;, F(0))
R(138, struct, P, long long f0 : 13 A(2); short f1 : 4; unsigned char f2 : 5; short f3 : 3;, F(0) F(1) F(2) F(3))
R(139, struct, A(8), long long f0 : 18; long long f1 : 23; short f2 : 16; int f3 : 8;, F(0) F(1) F(2) F(3))
R(140, struct, , unsigned char f0; short f1 : 14; char f2 : 8; long long : 38; long : 35; short : 14;, F(0) F(1) F(2))
R(141, struct, , unsigned char f0 : 8 A(2); long f1 : 47; long long f2 : 49 P; long f3 : 1; long long f4 : 62; long : 0;, F(0) F(1) F(2) F(3) F(4))
R(142, struct, P, unsigned char f0; int : 0 A(4); int f2 : 31 A(16) P; unsigned char f3 A(4) P; short f4 : 16;, F(0) F(2) F(3) F(4))
R(143, struct, , unsigned char f0 : 8; long f1 : 46; int f2;, F(0) F(1) F(2))
R(144, struct, P, _Bool : 0; unsigned char f1 P; short f2; int f3 A(16); long long f4; char f5;, F(1) F(2) F(3) F(4) F(5))
R(145, struct, A(4), unsigned char f0 : 3 A(8); short f1 : 8 P; long f2; long long f3; char f4; int f5 : 17 A(8);, F(0) F(1) F(2) F(3) F(4) F(5))
R(146, struct, , _Bool : 1; short f1 : 13; short f2; char f3 : 1 A(4); short f4 : 6;, F(1) F(2) F(3) F(4))
R(147, union, , short f0; char f1 : 3; char f2 : 1; int f3 : 7; long long f4 : 31; long : 24 A(4) P;, F(0) F(1) F(2) F(3) F(4))
R(148, union, , int f0 P;, F(0))
R(149, struct, A(2), unsigned char f0 : 3 A(2);, F(0))
#pragma pack()
static unsigned (*const all[])(void) = {
t0, t1, t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19, t20, t21, t22, t23, t24, t25, t26, t27, t28, t29, t30, t31, 
t32, t33, t34, t35, t36, t37, t38, t39, t40, t41, t42, t43, t44, t45, t46, t47, t48, t49, t50, t51, t52, t53, t54, t55, t56, t57, t58, t59, t60, t61, 
t62, t63, t64, t65, t66, t67, t68, t69, t70, t71, t72, t73, t74, t75, t76, t77, t78, t79, t80, t81, t82, t83, t84, t85, t86, t87, t88, t89, t90, t91, 
t92, t93, t94, t95, t96, t97, t98, t99, t100, t101, t102, t103, t104, t105, t106, t107, t108, t109, t110, t111, t112, t113, t114, t115, t116, t117, 
t118, t119, t120, t121, t122, t123, t124, t125, t126, t127, t128, t129, t130, t131, t132, t133, t134, t135, t136, t137, t138, t139, t140, t141, t142, 
t143, t144, t145, t146, t147, t148, t149, };
static const unsigned want[] = {
0x219abe64, 0xa45a8291, 0xfe165a2b, 0xf2f55eb, 0xb293a056, 0x907286ff, 0x434d9e04, 0x71b3a9f9, 0x7052fa75, 0x9f91cc07, 0x4a51227f, 0xe8b6ca64, 0xf303eca6, 0x8bb4683e,
0x56032e58, 0x6ca7c5c8, 0x1c619d2, 0xb351cc4f, 0x69e68a59, 0xd4ea93d9, 0xf1d76ddc, 0x88cc6afe, 0xe7d3940, 0x54995a15, 0xda5f98de, 0x9dd91d16, 0xcda11871, 0xb77d2c74,
0xd680806e, 0xaa9128e, 0xfb3264c6, 0x5c2def17, 0xf303eca6, 0xa29ba239, 0xdedc955b, 0x50c7984c, 0xebda310f, 0x9186e480, 0xb3e90c4b, 0x213fc68d, 0xf303eca6, 0x3a3b4638,
0xad304f3, 0xf6feca1f, 0x5942c20c, 0x8b8ffa97, 0xeb21f709, 0xc7e9d285, 0xb0b1b214, 0xe448ab06, 0xa6033549, 0x7b0f6b9c, 0x8e39a75b, 0xd7536b94, 0xab6e55f6, 0x467dd108,
0x3569725b, 0x6a9c4c89, 0xa8b85c24, 0xaf56ff7e, 0x831524e5, 0xc49ca738, 0x610057c4, 0xf35f1f2e, 0x6072d9ca, 0xd06f2d22, 0x96426e72, 0x4dbfb9dd, 0x1b35e69f, 0xed097d0a,
0x7e417297, 0xb5003ff3, 0xf3f9c941, 0x20e24507, 0xc8bbd0dc, 0xca37f84a, 0x8d704048, 0x86b0af29, 0x437603c5, 0xc49ca738, 0x35144fb6, 0xe3670831, 0x83b35658, 0x750373aa,
0x24abe469, 0xc44345d3, 0xd8f2be1c, 0x9144d482, 0x96a23b64, 0x1d348f28, 0x488f0062, 0xbdb8a5e1, 0x798e4796, 0xd6a42cd4, 0x5d64dffe, 0x2420840d, 0x3881e305, 0x7002b71c,
0xfeaeaf0d, 0x4867c2b7, 0xc66f487b, 0x416df746, 0xe3670831, 0xc6b2964b, 0xa1073f82, 0xddf3a3bf, 0xc739923a, 0x19523f63, 0x5ba30494, 0xff7beec1, 0x75417a5f, 0xc41eb3cc,
0x213fc68d, 0xa68af6fb, 0xe8a7ccc9, 0x303518c, 0x35b794f, 0x18f3edfa, 0x9cc6ab62, 0xbb005d6d, 0x3cd69829, 0xe1aa1fb4, 0xcd1a446d, 0x9f722581, 0xaebcb5f3, 0x4b82c415,
0x71ee7946, 0xe04e88fb, 0xea54506c, 0x46058054, 0x6c0e7df4, 0xe5e46750, 0x2c5456d1, 0x1a49ef50, 0x98d8a51d, 0xd394a80, 0xef416ce7, 0xba96346f, 0x2494be48, 0x2ed1d534,
0x69c11384, 0xb074a59, 0x43c3665b, 0x3c320d5f, 0xac974f54, 0xa3040604, 0x28db42fb, 0x48822276, 0x196965f4, 0xd19d13b5,
};

int main(void) {
  int bad = 0, n = sizeof all / sizeof *all;
  for (int i = 0; i < n; i++) {
    unsigned g = all[i]();
    if (g != want[i]) printf("record %d\n", i), bad = 1;
  }
  return bad;
}
