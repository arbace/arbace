/* ci-run verdict: exit 0. GNU's packed enumerations (queue 816, K3-D5; doc/core/K3-BRIEF.md §3.1's gap 4): the attribute
   after `enum` and after the enumeration's `}` (the kernel's `} __packed;`), in a declaration's specifiers, a typedef, a
   member, a type name and a function's result; ranges needing 1, 2, 4 and 8 bytes, unsigned and signed; a fixed underlying type (C23), which
   packed leaves alone; placement in structures packed and not, a union, arrays, and bit-fields of packed enumerated types.
   Expected values from gcc 15.2's source, not yet from its run (owed to the oracle tier: bin/ci record-ref --corpus ci-run
   --only packed-enum.c): c-decl.cc finish_enum (10175-10235) gives a packed enumeration without a fixed type the narrowest
   integer type of the precision its values need, signed when one is negative (tree.cc 6634 tree_int_cst_min_precision,
   c-common.cc 2343 c_common_type_for_size); c-parser.cc 4160-4163 gives it the attributes after `}`; c-typeck.cc 1613-1628
   makes it compatible with that type; bit-fields stay inside a unit of their type's alignment unless packed (the SysV
   psABI's rule, as ms-struct.c's gcc_struct cases). The program checks itself (abort on a difference) and prints what it
   measured, its output flushed before abort keeps every FAIL line. The review of 816 added p11 (packed before the specifiers
   stays the member's when the enumeration is packed after `}`) and ret1 (a defined function's result type). */
#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <string.h>
static int fails;
#define EQ(x, v) do { if ((long long)(x) != (long long)(v)) { printf("FAIL %s: %lld, want %lld\n", #x, (long long)(x), (long long)(v)); fails++; } } while (0)
#define SZ(T, s, a) do { printf("%s %zu %zu\n", #T, sizeof(T), _Alignof(T)); EQ(sizeof(T), s); EQ(_Alignof(T), a); } while (0)
/* the byte holding a bit-field's lowest bit and that bit's position in it: the field set to all ones in a zeroed object */
#define BIT(T, f, byte, bit) do { T x; memset(&x, 0, sizeof x); x.f = -1; const unsigned char *b = (const unsigned char *)&x; \
    size_t i = 0; while (i < sizeof x && !b[i]) i++; int k = 0; while (i < sizeof x && !((b[i] >> k) & 1)) k++; \
    printf("%s.%s at %zu:%d\n", #T, #f, i, k); EQ(i, byte); EQ(k, bit); } while (0)
#define KIND(x) _Generic((x), signed char: "schar", unsigned char: "uchar", short: "short", unsigned short: "ushort", \
    int: "int", unsigned int: "uint", long: "long", unsigned long: "ulong", default: "other")
#define IS(x, k) do { printf("%s is %s\n", #x, KIND(x)); if (strcmp(KIND(x), k)) { printf("FAIL %s: %s, want %s\n", #x, KIND(x), k); fails++; } } while (0)

/* after `enum`, and after `}` (both spellings) */
enum __attribute__((packed)) u1 { U1A, U1B = 255 };          /* 0..255: precision 8, unsigned char */
enum u2 { U2A = 256 } __attribute__((packed));               /* precision 9: unsigned short */
enum u2m { U2M = 65535 } __attribute__((__packed__));         /* precision 16: unsigned short */
enum u4 { U4A = 65536 } __attribute__((packed));             /* precision 17: unsigned int */
enum u4m { U4M = 4294967295u } __attribute__((packed));      /* precision 32: unsigned int */
enum u8 { U8A = 4294967296 } __attribute__((packed));        /* precision 33: unsigned long */
enum z1 { Z1A } __attribute__((packed));                     /* 0 alone: precision 1, unsigned char */
/* negative enumerators: signed, one bit more */
enum s1 { S1A = -128, S1B = 127 } __attribute__((packed));   /* precision 8: signed char */
enum s2 { S2A = -1, S2B = 128 } __attribute__((packed));     /* 128 signed: precision 9, short */
enum s2n { S2N = -129 } __attribute__((packed));             /* ~-129 = 128: precision 9, short */
enum s4 { S4A = -32769 } __attribute__((packed));            /* precision 17: int */
enum s8 { S8A = -1, S8B = 2147483648 } __attribute__((packed)); /* precision 33: long */
/* the kernel's shape (arch/x86/include/asm/cpuid/types.h's register index) */
enum regs { R_EAX, R_EBX, R_ECX, R_EDX } __attribute__((__packed__));
/* not packed: int's size, as before */
enum plain { PL0, PL1 = 255 };
/* a fixed underlying type (C23 6.7.3.3): packed changes nothing */
enum f2 : unsigned short { F2A } __attribute__((packed));
enum __attribute__((packed)) f4 : int { F4A = 1 };
enum f1 : unsigned char { F1A };
/* in a declarator's specifiers and a typedef */
enum { V0, V1 = 1000 } __attribute__((packed)) var2;
typedef enum { T0 = 70000 } __attribute__((packed)) t4;
typedef enum __attribute__((packed)) { T1 = -2 } t1;

/* placement */
struct p1 { char c; enum u2 e; char d; };
struct p2 { enum u1 a, b; int i; };
struct p3 { char c; enum u8 e; };
struct __attribute__((packed)) p4 { char c; enum u4 e; };
struct p5 { char c; enum s1 e[3]; short h; };
struct p6 { enum u1 e; };
union p7 { enum u2 e; char c[3]; };
struct p8 { char c; enum { P8A = 300 } __attribute__((packed)) m; };
struct p9 { char c; enum __attribute__((packed)) { P9A = -5 } m; int i; };
struct p10 { char c; enum regs r; enum plain p; };
struct p11 { char c; __attribute__((packed)) enum { P11A = 1 << 20 } __attribute__((packed)) e; };
/* bit-fields of packed enumerated types */
struct b1 { enum u1 a : 3; enum u1 b : 6; };
struct __attribute__((packed)) b2 { enum u1 a : 3; enum u1 b : 6; };
struct b3 { char c; enum u2 x : 9; };
struct b4 { enum s1 s : 4; enum u1 u : 4; };
struct b5 { enum { B5A, B5B } __attribute__((packed)) g : 3, h : 2; char c; };
struct b6 { char c; enum { B6A = 300 } __attribute__((packed)) x : 9; };
/* a function's result */
enum { R1A = 1, R1B = 200 } __attribute__((packed)) ret1(void) { return R1B; }

int main(void) {
  SZ(enum u1, 1, 1); SZ(enum u2, 2, 2); SZ(enum u2m, 2, 2); SZ(enum u4, 4, 4); SZ(enum u4m, 4, 4); SZ(enum u8, 8, 8);
  SZ(enum z1, 1, 1);
  SZ(enum s1, 1, 1); SZ(enum s2, 2, 2); SZ(enum s2n, 2, 2); SZ(enum s4, 4, 4); SZ(enum s8, 8, 8);
  SZ(enum regs, 1, 1); SZ(enum plain, 4, 4);
  SZ(enum f2, 2, 2); SZ(enum f4, 4, 4); SZ(enum f1, 1, 1);
  SZ(t4, 4, 4); SZ(t1, 1, 1);
  printf("var2 %zu\n", sizeof var2); EQ(sizeof var2, 2);
  printf("cast %zu\n", sizeof((enum { W0 = -1 } __attribute__((packed)))0)); EQ(sizeof((enum { W1 = -1 } __attribute__((packed)))0), 1);
  /* the compatible type, by _Generic */
  IS((enum u1)0, "uchar"); IS((enum u2)0, "ushort"); IS((enum u4)0, "uint"); IS((enum u8)0, "ulong");
  IS((enum s1)0, "schar"); IS((enum s2)0, "short"); IS((enum s4)0, "int"); IS((enum s8)0, "long");
  IS((enum plain)0, "uint"); IS((enum f2)0, "ushort");
  /* conversions to the narrow types */
  { int a = (enum s1)200, b = (enum u1)200, c = (enum s2)40000; long d = (enum u2)70000;
    printf("conv %d %d %d %ld\n", a, b, c, d); EQ(a, -56); EQ(b, 200); EQ(c, -25536); EQ(d, 4464);
    enum u1 e = U1B; e++; enum s1 f = S1B; f++;
    printf("wrap %d %d\n", (int)e, (int)f); EQ(e, 0); EQ(f, -128); }
  /* placement */
  SZ(struct p1, 6, 2); EQ(offsetof(struct p1, e), 2); EQ(offsetof(struct p1, d), 4);
  SZ(struct p2, 8, 4); EQ(offsetof(struct p2, b), 1); EQ(offsetof(struct p2, i), 4);
  SZ(struct p3, 16, 8); EQ(offsetof(struct p3, e), 8);
  SZ(struct p4, 5, 1); EQ(offsetof(struct p4, e), 1);
  SZ(struct p5, 6, 2); EQ(offsetof(struct p5, e), 1); EQ(offsetof(struct p5, h), 4);
  SZ(struct p6, 1, 1); SZ(union p7, 4, 2);
  SZ(struct p8, 4, 2); EQ(offsetof(struct p8, m), 2);
  SZ(struct p9, 8, 4); EQ(offsetof(struct p9, m), 1); EQ(offsetof(struct p9, i), 4);
  SZ(struct p10, 8, 4); EQ(offsetof(struct p10, r), 1); EQ(offsetof(struct p10, p), 4);
  SZ(struct p11, 5, 1); EQ(offsetof(struct p11, e), 1);
  printf("ret1 %zu %d\n", sizeof(ret1()), (int)ret1()); EQ(sizeof(ret1()), 1); IS(ret1(), "uchar"); EQ(ret1(), 200);
  { enum u1 arr[10]; printf("arr %zu\n", sizeof arr); EQ(sizeof arr, 10); }
  /* bit-fields */
  SZ(struct b1, 2, 1); BIT(struct b1, a, 0, 0); BIT(struct b1, b, 1, 0);
  SZ(struct b2, 2, 1); BIT(struct b2, a, 0, 0); BIT(struct b2, b, 0, 3);
  SZ(struct b3, 4, 2); BIT(struct b3, x, 2, 0);
  SZ(struct b4, 1, 1); BIT(struct b4, s, 0, 0); BIT(struct b4, u, 0, 4);
  SZ(struct b5, 2, 1); BIT(struct b5, g, 0, 0); BIT(struct b5, h, 0, 3); EQ(offsetof(struct b5, c), 1);
  SZ(struct b6, 4, 2); BIT(struct b6, x, 2, 0);
  { struct b4 v = { -3, 15 }; printf("b4 %d %d\n", (int)v.s, (int)v.u); EQ(v.s, -3); EQ(v.u, 15);
    struct b1 w = { 5, 33 }; printf("b1 %d %d\n", (int)w.a, (int)w.b); EQ(w.a, 5); EQ(w.b, 33); }
  printf("packed-enum: %d failing\n", fails);
  fflush(stdout);
  if (fails) abort();
  return 0;
}
