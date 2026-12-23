/* ci-run verdict: exit 0. #pragma pack as gcc 15.2 reads it (c-pragma.cc): a push's name, a pop by name, a pop with no push, pack(0), the values and spellings it
   ignores (3, 32, 1+2, a name, no parenthesis); a pragma among a record's members is in force at the record's `}` and stays after it; and a
   bit-field of a type aligned past its size, which starts at that alignment unless its width is a machine mode's. Each record's size
   and alignment are gcc 15.2's. Before c-silent-3-1223 ci lost the pragmas among members, a push without a number, a name and a pop by it, divided by zero under pack(0),
   and took pack(3) for a limit. */
typedef int A16 __attribute__((aligned(16)));
typedef char A4 __attribute__((aligned(4)));
typedef int A8 __attribute__((aligned(8)));
typedef long L16 __attribute__((aligned(16)));
typedef short H8 __attribute__((aligned(8)));
#pragma pack(1)
#pragma pack(push)
#pragma pack(4)
#pragma pack(pop)
struct r0 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(push,x)
#pragma pack(2)
struct r1 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(push,1)
#pragma pack(push,n,2)
#pragma pack(push,4)
#pragma pack(pop,n)
struct r2 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(push,1)
#pragma pack(push,n,2)
#pragma pack(push,4)
#pragma pack(pop)
struct r3 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(push,1)
#pragma pack(push,n,2)
#pragma pack(push,4)
#pragma pack(pop,zz)
struct r4 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(2)
#pragma pack(0)
struct r5 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(2)
#pragma pack(3)
struct r6 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(2)
#pragma pack(1+2)
struct r7 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(2)
#pragma pack(32)
struct r8 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(2)
#pragma pack(push,3)
#pragma pack(pop)
struct r9 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(2)
#pragma pack(pop)
struct r10 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(2)
#pragma pack(x)
struct r11 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(2)
#pragma pack 1
struct r12 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(2)
#pragma pack(1
struct r13 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(push,4)
#pragma pack(1)
#pragma pack(pop)
struct r14 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(2)
#pragma pack(push,0)
struct r15 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(2)
#pragma pack(push,0)
#pragma pack(pop)
struct r16 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(0x2)
struct r17 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(02)
struct r18 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(1UL)
struct r19 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(1)
#pragma pack(16)
struct r20 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(1)
#pragma pack()
struct r21 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(push,1)
#pragma pack(pop,2)
struct r22 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(push,a,1)
#pragma pack(push,b,2)
#pragma pack(pop,a)
struct r23 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(4)
#pragma pack(push)
#pragma pack(1)
#pragma pack(push)
#pragma pack(2)
#pragma pack(pop)
struct r24 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(1) x
struct r25 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(push,1,2)
struct r26 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(push,q)
#pragma pack(1)
#pragma pack(pop,q)
struct r27 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(push , 1)
#pragma pack ( pop )
struct r28 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(push,4,nm)
#pragma pack(1)
#pragma pack(pop,nm)
struct r29 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(1)
#pragma pack(push,4,nm)
struct r30 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(0b100)
struct r31 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(2wb)
struct r32 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(0b1'0)
struct r33 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(18446744073709551617)
struct r34 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(4294967298)
struct r35 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(2)
#pragma pack(4.0)
struct r36 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
#pragma pack(2)
#pragma pack(push,4,4)
struct r37 {char a; long b; short c:9; long d:40;};
#pragma pack(pop)
#pragma pack(pop)
#pragma pack(pop)
#pragma pack()
struct r38 {char a;
#pragma pack(1)
long b;};
struct r39 {char a; long b;};
#pragma pack()
struct r40 {char a; long b;
#pragma pack(2)
};
struct r41 {char a; long b;};
#pragma pack()
struct r42 {
#pragma pack(2)
char a; long b;};
struct r43 {char a; long b;};
#pragma pack()
struct r44 {char a; struct {char x;
#pragma pack(1)
long y;} i; long z;
#pragma pack(4)
};
struct r45 {char a; long b;};
#pragma pack()
struct r46 {char a; union {char x;
#pragma pack(push,1)
long y;
#pragma pack(pop)
} i; long z;};
struct r47 {char a; long b;};
#pragma pack()
struct r48 {char a; long b:40;
#pragma pack(1)
int c:30; char d;};
struct r49 {char a; long b;};
#pragma pack()
struct r50 {char a; A16 f:2;};
struct r51 {char a; A4 f:8; char b;};
struct r52 {char a; A16 :3; char b;};
struct r53 {int a:20; A8 f:9; A8 g:9;};
struct r54 {char a; A8 f:32; char b;};
struct r55 {int a; A8 f:32; char b;};
struct r56 {short a; H8 f:16; H8 g:3; H8 h:16;};
struct r57 {char a; L16 f:64; L16 g:5; L16 h:64;};
struct r58 {char a; A16 f:7; A16 g:7; char b;};
struct r59 {char a; A16 f:2 __attribute__((packed)); char b;};
struct r60 {char a; A16 :0; char b;};
struct r61 {A4 a:3; A4 b:3; A4 c:8;};
struct r62 {char a; A8 f:16; char b;};
struct r63 {char a, a2; A8 f:16; A8 g:16; char b;};
struct r64 {int a; L16 f:32; L16 g:33;};

int main(void) {
  int bad = 0;
#define W(n, s, a) bad += sizeof(struct r##n) != s || _Alignof(struct r##n) != a
  W(0, 16, 1);
  W(1, 18, 2);
  W(2, 16, 1);
  W(3, 18, 2);
  W(4, 18, 2);
  W(5, 24, 8);
  W(6, 18, 2);
  W(7, 18, 2);
  W(8, 18, 2);
  W(9, 18, 2);
  W(10, 18, 2);
  W(11, 18, 2);
  W(12, 18, 2);
  W(13, 18, 2);
  W(14, 24, 8);
  W(15, 24, 8);
  W(16, 18, 2);
  W(17, 18, 2);
  W(18, 18, 2);
  W(19, 16, 1);
  W(20, 24, 8);
  W(21, 24, 8);
  W(22, 16, 1);
  W(23, 24, 8);
  W(24, 16, 1);
  W(25, 16, 1);
  W(26, 24, 8);
  W(27, 24, 8);
  W(28, 24, 8);
  W(29, 24, 8);
  W(30, 20, 4);
  W(31, 20, 4);
  W(32, 18, 2);
  W(33, 18, 2);
  W(34, 16, 1);
  W(35, 18, 2);
  W(36, 18, 2);
  W(37, 18, 2);
  W(38, 9, 1);
  W(39, 9, 1);
  W(40, 10, 2);
  W(41, 10, 2);
  W(42, 10, 2);
  W(43, 10, 2);
  W(44, 20, 4);
  W(45, 12, 4);
  W(46, 24, 8);
  W(47, 16, 8);
  W(48, 11, 1);
  W(49, 9, 1);
  W(50, 32, 16);
  W(51, 4, 4);
  W(52, 18, 1);
  W(53, 24, 8);
  W(54, 16, 8);
  W(55, 16, 8);
  W(56, 24, 8);
  W(57, 64, 16);
  W(58, 48, 16);
  W(59, 3, 1);
  W(60, 17, 1);
  W(61, 12, 4);
  W(62, 16, 8);
  W(63, 8, 8);
  W(64, 32, 16);
  /* a value where the layout puts it */
  struct r53 v = {0};
  v.f = 1, v.g = -2;
  bad += ((unsigned char *)&v)[8] != 1 || ((unsigned char *)&v)[16] != 0xfe;
  return bad;
}
