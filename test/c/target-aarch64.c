/* What gcc decides by the machine, for aarch64 (doc/c/SPEC.md 11.5; arbace.c.target; kernel-arm64-c2r-1226). Every number here is gcc 15.2.0's,
   the pinned aarch64-alpine-linux-musl one: the sizes, alignments and offsets of sections 1 and 2 were read from the .word lines of its assembly
   for an array of them, the rest asked as assertions, and gcc -std=gnu11 -fsyntax-only takes the whole file without a word but -Wpedantic's.
   test/c/target-aarch64.bash asks our checker the same, with no gcc: every assertion holds under aarch64, and fails for some fact of its
   machine set to x86-64's (its controls). Own code. */
/* 1. unnamed bit-fields: how they align their record, by width, under packed, #pragma pack, a typedef's alignment and their own */
struct z0 { char a; int : 0; };
_Static_assert (sizeof (struct z0) == 4 && _Alignof (struct z0) == 4, "");
struct z1 { char a; int : 5; };
_Static_assert (sizeof (struct z1) == 4 && _Alignof (struct z1) == 4, "");
struct __attribute__((packed)) z2 { char a; int : 0; char b; };
_Static_assert (sizeof (struct z2) == 8 && _Alignof (struct z2) == 4 && __builtin_offsetof (struct z2, b) == 4, "");
struct __attribute__((packed)) z3 { char a; int : 5; char b; };
_Static_assert (sizeof (struct z3) == 3 && _Alignof (struct z3) == 1 && __builtin_offsetof (struct z3, b) == 2, "");
#pragma pack(push, 2)
struct z4 { char a; int : 0; char b; };
_Static_assert (sizeof (struct z4) == 8 && _Alignof (struct z4) == 4 && __builtin_offsetof (struct z4, b) == 4, "");
struct z5 { char a; int : 5; char b; };
_Static_assert (sizeof (struct z5) == 4 && _Alignof (struct z5) == 2 && __builtin_offsetof (struct z5, b) == 2, "");
struct z6 { char a; int x : 5; char b; };
_Static_assert (sizeof (struct z6) == 4 && _Alignof (struct z6) == 2 && __builtin_offsetof (struct z6, b) == 2, "");
union z7 { char a; int : 5; };
_Static_assert (sizeof (union z7) == 2 && _Alignof (union z7) == 2, "");
union z8 { char a; int : 0; };
_Static_assert (sizeof (union z8) == 4 && _Alignof (union z8) == 4, "");
#pragma pack(pop)
union z9 { char a; int : 0; };
_Static_assert (sizeof (union z9) == 4 && _Alignof (union z9) == 4, "");
union za { char a; long : 9; };
_Static_assert (sizeof (union za) == 8 && _Alignof (union za) == 8, "");
union __attribute__((packed)) zb { char a; long : 9; };
_Static_assert (sizeof (union zb) == 2 && _Alignof (union zb) == 1, "");
union __attribute__((packed)) zc { char a; long : 0; };
_Static_assert (sizeof (union zc) == 8 && _Alignof (union zc) == 8, "");
typedef int A8 __attribute__((aligned(8)));
typedef int A2 __attribute__((aligned(2)));
struct zd { char a; A8 : 3; };
_Static_assert (sizeof (struct zd) == 16 && _Alignof (struct zd) == 8, "");
struct ze { char a; A2 : 3; };
_Static_assert (sizeof (struct ze) == 2 && _Alignof (struct ze) == 2, "");
struct zf { char a; A2 : 0; char b; };
_Static_assert (sizeof (struct zf) == 4 && _Alignof (struct zf) == 2 && __builtin_offsetof (struct zf, b) == 2, "");
struct zg { char a; A8 : 0; char b; };
_Static_assert (sizeof (struct zg) == 16 && _Alignof (struct zg) == 8 && __builtin_offsetof (struct zg, b) == 8, "");
struct zh { char a; int : 3 __attribute__((packed)); char b; };
_Static_assert (sizeof (struct zh) == 3 && _Alignof (struct zh) == 1 && __builtin_offsetof (struct zh, b) == 2, "");
struct zi { char a; int : 3 __attribute__((aligned(16))); char b; };
_Static_assert (sizeof (struct zi) == 32 && _Alignof (struct zi) == 16 && __builtin_offsetof (struct zi, b) == 17, "");
struct zj { char a; int x : 3 __attribute__((packed)); char b; };
_Static_assert (sizeof (struct zj) == 3 && _Alignof (struct zj) == 1 && __builtin_offsetof (struct zj, b) == 2, "");
struct zk { _Bool a : 1; long : 0; _Bool b : 1; };
_Static_assert (sizeof (struct zk) == 16 && _Alignof (struct zk) == 8, "");
struct zl { char a; char : 0; char b; };
_Static_assert (sizeof (struct zl) == 2 && _Alignof (struct zl) == 1 && __builtin_offsetof (struct zl, b) == 1, "");
struct zm { char a; short : 3; int c : 7; };
_Static_assert (sizeof (struct zm) == 4 && _Alignof (struct zm) == 4, "");
struct zn { int : 0; };
_Static_assert (sizeof (struct zn) == 0 && _Alignof (struct zn) == 4, "");
struct zo { long : 3; };
_Static_assert (sizeof (struct zo) == 8 && _Alignof (struct zo) == 8, "");
struct zp { char a; _BitInt(9) : 3; };
_Static_assert (sizeof (struct zp) == 2 && _Alignof (struct zp) == 2, "");
struct zq { char a; __int128 : 3; };
_Static_assert (sizeof (struct zq) == 16 && _Alignof (struct zq) == 16, "");
struct zr { char a; __int128 : 0; };
_Static_assert (sizeof (struct zr) == 16 && _Alignof (struct zr) == 16, "");
struct zs { char a; _BitInt(70) : 3; };
_Static_assert (sizeof (struct zs) == 16 && _Alignof (struct zs) == 16, "");
struct zt { char a : 3; int : 0; };
_Static_assert (sizeof (struct zt) == 4 && _Alignof (struct zt) == 4, "");
struct zu { int : 0; char a; };
_Static_assert (sizeof (struct zu) == 4 && _Alignof (struct zu) == 4, "");
struct zv { char a; int : 0 __attribute__((packed)); char b; };
_Static_assert (sizeof (struct zv) == 8 && _Alignof (struct zv) == 4 && __builtin_offsetof (struct zv, b) == 4, "");
struct zw { char a; enum { E1 } : 3; };
_Static_assert (sizeof (struct zw) == 4 && _Alignof (struct zw) == 4, "");
struct zx { char a; int : 0 __attribute__((aligned(16))); char b; };
_Static_assert (sizeof (struct zx) == 32 && _Alignof (struct zx) == 16 && __builtin_offsetof (struct zx, b) == 16, "");

/* 2. other types: _BitInt past 64 bits, vectors, long double, __int128, _Atomic structures, va_list, `aligned` alone, mode */
struct b1 { char c; _BitInt(65) x; };
_Static_assert (sizeof (struct b1) == 32 && _Alignof (struct b1) == 16 && __builtin_offsetof (struct b1, x) == 16, "");
struct b2 { char c; _BitInt(129) x; };
_Static_assert (sizeof (struct b2) == 48 && _Alignof (struct b2) == 16 && __builtin_offsetof (struct b2, x) == 16, "");
struct b3 { char c; _BitInt(33) x; };
_Static_assert (sizeof (struct b3) == 16 && _Alignof (struct b3) == 8 && __builtin_offsetof (struct b3, x) == 8, "");
struct b4 { char c; _BitInt(128) x; };
_Static_assert (sizeof (struct b4) == 32 && _Alignof (struct b4) == 16 && __builtin_offsetof (struct b4, x) == 16, "");
struct b5 { char c; _BitInt(17) x; };
_Static_assert (sizeof (struct b5) == 8 && _Alignof (struct b5) == 4 && __builtin_offsetof (struct b5, x) == 4, "");
typedef int v32 __attribute__((vector_size(32)));
typedef int v16 __attribute__((vector_size(16)));
typedef int v8 __attribute__((vector_size(8)));
typedef int v64 __attribute__((vector_size(64)));
struct c1 { char c; v32 x; };
_Static_assert (sizeof (struct c1) == 48 && _Alignof (struct c1) == 16 && __builtin_offsetof (struct c1, x) == 16, "");
struct c2 { char c; v16 x; };
_Static_assert (sizeof (struct c2) == 32 && _Alignof (struct c2) == 16 && __builtin_offsetof (struct c2, x) == 16, "");
struct c3 { char c; v8 x; };
_Static_assert (sizeof (struct c3) == 16 && _Alignof (struct c3) == 8 && __builtin_offsetof (struct c3, x) == 8, "");
struct c4 { char c; v64 x; };
_Static_assert (sizeof (struct c4) == 80 && _Alignof (struct c4) == 16 && __builtin_offsetof (struct c4, x) == 16, "");
struct d1 { char c; long double x; };
_Static_assert (sizeof (struct d1) == 32 && _Alignof (struct d1) == 16 && __builtin_offsetof (struct d1, x) == 16, "");
struct d2 { char c; __int128 x; };
_Static_assert (sizeof (struct d2) == 32 && _Alignof (struct d2) == 16 && __builtin_offsetof (struct d2, x) == 16, "");
struct d3 { char c; _Float128 x; };
_Static_assert (sizeof (struct d3) == 32 && _Alignof (struct d3) == 16 && __builtin_offsetof (struct d3, x) == 16, "");
struct d4 { char c; _Decimal128 x; };
_Static_assert (sizeof (struct d4) == 32 && _Alignof (struct d4) == 16 && __builtin_offsetof (struct d4, x) == 16, "");
struct d5 { char c; _Float16 x; };
_Static_assert (sizeof (struct d5) == 4 && _Alignof (struct d5) == 2 && __builtin_offsetof (struct d5, x) == 2, "");
struct d6 { char c; _Complex double x; };
_Static_assert (sizeof (struct d6) == 24 && _Alignof (struct d6) == 8 && __builtin_offsetof (struct d6, x) == 8, "");
struct d7 { char c; _Atomic struct { long a, b; } x; };
_Static_assert (sizeof (struct d7) == 32 && _Alignof (struct d7) == 16 && __builtin_offsetof (struct d7, x) == 16, "");
struct d8 { char c; __builtin_va_list x; };
_Static_assert (sizeof (struct d8) == 40 && _Alignof (struct d8) == 8 && __builtin_offsetof (struct d8, x) == 8, "");
struct d9 { char c; int x __attribute__((aligned)); };
_Static_assert (sizeof (struct d9) == 32 && _Alignof (struct d9) == 16 && __builtin_offsetof (struct d9, x) == 16, "");
struct da { char c; _Complex long double x; };
_Static_assert (sizeof (struct da) == 48 && _Alignof (struct da) == 16 && __builtin_offsetof (struct da, x) == 16, "");
struct db { char c; _Atomic long x; };
_Static_assert (sizeof (struct db) == 16 && _Alignof (struct db) == 8 && __builtin_offsetof (struct db, x) == 8, "");
struct dc { char c; void (*x)(void); };
_Static_assert (sizeof (struct dc) == 16 && _Alignof (struct dc) == 8, "");
struct dd { char c; _Atomic struct { char q[3]; } x; };
_Static_assert (sizeof (struct dd) == 4 && _Alignof (struct dd) == 1 && __builtin_offsetof (struct dd, x) == 1, "");
struct de { char c; __bf16 x; };
_Static_assert (sizeof (struct de) == 4 && _Alignof (struct de) == 2 && __builtin_offsetof (struct de, x) == 2, "");
struct df { char c; __attribute__((mode(word))) int x; };
_Static_assert (sizeof (struct df) == 16 && _Alignof (struct df) == 8 && __builtin_offsetof (struct df, x) == 8, "");
struct dg { char c; __attribute__((mode(TI))) int x; };
_Static_assert (sizeof (struct dg) == 32 && _Alignof (struct dg) == 16 && __builtin_offsetof (struct dg, x) == 16, "");

/* 3. a function's alignment, small and large vectors, _BitInt's limb */
typedef char v1 __attribute__((vector_size(1)));
typedef char v2 __attribute__((vector_size(2)));
typedef char v4 __attribute__((vector_size(4)));
typedef char v128 __attribute__((vector_size(128)));
_Static_assert (__alignof__ (int (void)) == 4 && __alignof__ (void) == 1, "");
_Static_assert (__alignof__ (v1) == 1 && __alignof__ (v2) == 2 && __alignof__ (v4) == 4 && __alignof__ (v128) == 16 && sizeof (v128) == 128, "");
_Static_assert (sizeof (_BitInt(65)) == 16 && sizeof (_BitInt(129)) == 32 && sizeof (_BitInt(257)) == 48 && _Alignof (_BitInt(65)) == 16 && _Alignof (_BitInt(64)) == 8, "");

/* 4. plain char and wchar_t are unsigned, in the preprocessor too */
_Static_assert ('\xff' == 255 && (char) -1 > 0, "");
_Static_assert (_Generic ((char) 1, char: 1, default: 0), "");
_Static_assert (L'\xffffffff' > 0, "");
_Static_assert (_Generic (L'a', unsigned: 1, default: 0) && _Generic (L"a", unsigned *: 1, default: 0), "");
#if L'\xffffffff' < 0 || '\xff' < 0
_Static_assert (0, "a character constant in #if");
#endif
#if !defined __aarch64__ || defined __x86_64__ || !defined __CHAR_UNSIGNED__ || __SIZEOF_WCHAR_T__ != 4
_Static_assert (0, "the predefined macros");
#endif
#if !__has_attribute (aarch64_vector_pcs) || __has_attribute (ms_abi) || !__has_attribute (packed)
_Static_assert (0, "the machine's attributes");
#endif

/* 5. long double is binary128: a significand of 113 bits */
_Static_assert (1.0L + 0x1p-100L != 1.0L && 1.0L + 0x1p-120L == 1.0L, "");
_Static_assert (1.0f64x + 0x1p-100f64x != 1.0f64x, "");

/* 6. va_list is a structure of five members, and a parameter of its type a copy */
_Static_assert (sizeof (__builtin_va_list) == 32 && _Alignof (__builtin_va_list) == 8, "");
int variadic (int n, ...)
{
  __builtin_va_list a, b;
  __builtin_va_start (a, n);
  __builtin_va_copy (b, a);
  int r = __builtin_va_arg (a, int);
  __builtin_va_end (a);
  __builtin_va_end (b);
  _Static_assert (sizeof a == 32 && __builtin_offsetof (__builtin_va_list, __gr_top) == 8 && __builtin_offsetof (__builtin_va_list, __vr_top) == 16
                  && __builtin_offsetof (__builtin_va_list, __gr_offs) == 24 && __builtin_offsetof (__builtin_va_list, __vr_offs) == 28, "");
  __builtin_va_list *p = &a;
  return r + p->__gr_offs + a.__vr_offs + (a.__stack != a.__gr_top) + (a.__vr_top == 0);
}
int takes (__builtin_va_list ap) { _Static_assert (sizeof ap == 32, ""); return __builtin_va_arg (ap, int); }

/* 7. ms_struct is x86's: ignored here (gcc warns) */
struct __attribute__((ms_struct)) ms { char a : 3; int b : 4; };
_Static_assert (sizeof (struct ms) == 4, "");
