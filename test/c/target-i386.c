/* What gcc decides by the machine, for i386 (doc/c/SPEC.md 11.3; arbace.c.target; k16-1227). Every number of sections 1 and 2 is gcc 15.2.0's, the
   pinned one with -std=gnu11 -m16 -march=i386, read from the .long lines of its assembly for an array of them; the rest is asked as assertions, and
   that gcc takes the whole file without an error. test/c/target-i386.bash asks our checker the same, with no gcc: every assertion holds under
   i386, and fails for some fact of its machine set to x86-64's (its controls). Own code. */
/* 1. records */
struct a0 { char a; long b; char c; };
_Static_assert (sizeof (struct a0) == 12 && _Alignof (struct a0) == 4, "");
struct a1 { char a; long long b; char c; };
_Static_assert (sizeof (struct a1) == 16 && _Alignof (struct a1) == 4 && __builtin_offsetof (struct a1, b) == 4 && __builtin_offsetof (struct a1, c) == 12, "");
struct a2 { char a; unsigned long long b[3]; short c; };
_Static_assert (sizeof (struct a2) == 32 && _Alignof (struct a2) == 4 && __builtin_offsetof (struct a2, b) == 4 && __builtin_offsetof (struct a2, c) == 28, "");
struct a3 { char a; double b; float c; };
_Static_assert (sizeof (struct a3) == 16 && _Alignof (struct a3) == 4 && __builtin_offsetof (struct a3, b) == 4 && __builtin_offsetof (struct a3, c) == 12, "");
struct a4 { char a; long double b; char c; };
_Static_assert (sizeof (struct a4) == 20 && _Alignof (struct a4) == 4 && __builtin_offsetof (struct a4, b) == 4 && __builtin_offsetof (struct a4, c) == 16, "");
struct a5 { char a; void *b; char c; };
_Static_assert (sizeof (struct a5) == 12 && _Alignof (struct a5) == 4 && __builtin_offsetof (struct a5, b) == 4 && __builtin_offsetof (struct a5, c) == 8, "");
struct a6 { char a; void (*b[2]) (int); char c; };
_Static_assert (sizeof (struct a6) == 16 && _Alignof (struct a6) == 4 && __builtin_offsetof (struct a6, b) == 4 && __builtin_offsetof (struct a6, c) == 12, "");
struct a7 { char a; _Atomic long long b; };
_Static_assert (sizeof (struct a7) == 16 && _Alignof (struct a7) == 8 && __builtin_offsetof (struct a7, b) == 8, "");
struct a8 { char a; long long b __attribute__ ((aligned (8))); };
_Static_assert (sizeof (struct a8) == 16 && _Alignof (struct a8) == 8 && __builtin_offsetof (struct a8, b) == 8, "");
typedef long long L8 __attribute__ ((aligned (8))); struct a9 { char a; L8 b; };
_Static_assert (sizeof (struct a9) == 16 && _Alignof (struct a9) == 8 && __builtin_offsetof (struct a9, b) == 8, "");
struct __attribute__ ((packed)) b0 { char a; long long b; long c; };
_Static_assert (sizeof (struct b0) == 13 && _Alignof (struct b0) == 1 && __builtin_offsetof (struct b0, b) == 1 && __builtin_offsetof (struct b0, c) == 9, "");
struct b1 { char a; struct { long long x; } b; };
_Static_assert (sizeof (struct b1) == 12 && _Alignof (struct b1) == 4 && __builtin_offsetof (struct b1, b) == 4, "");
union b2 { char a; long long b; double c[2]; };
_Static_assert (sizeof (union b2) == 16 && _Alignof (union b2) == 4 && __builtin_offsetof (union b2, b) == 0, "");
struct b3 { char a; _Complex double b; };
_Static_assert (sizeof (struct b3) == 20 && _Alignof (struct b3) == 4 && __builtin_offsetof (struct b3, b) == 4, "");
struct b4 { char a; _Complex long double b; };
_Static_assert (sizeof (struct b4) == 28 && _Alignof (struct b4) == 4 && __builtin_offsetof (struct b4, b) == 4, "");
struct b5 { char a; __builtin_va_list b; };
_Static_assert (sizeof (struct b5) == 8 && _Alignof (struct b5) == 4 && __builtin_offsetof (struct b5, b) == 4, "");
struct b6 { char a; enum { E1 = 5000000000LL } b; };
_Static_assert (sizeof (struct b6) == 12 && _Alignof (struct b6) == 4 && __builtin_offsetof (struct b6, b) == 4, "");
struct b7 { char a; _Float128 b; };
_Static_assert (sizeof (struct b7) == 32 && _Alignof (struct b7) == 16 && __builtin_offsetof (struct b7, b) == 16, "");
struct b8 { char a; _Decimal64 b; };
_Static_assert (sizeof (struct b8) == 16 && _Alignof (struct b8) == 8 && __builtin_offsetof (struct b8, b) == 8, "");
struct b9 { char a; int b __attribute__ ((vector_size (8))); };
_Static_assert (sizeof (struct b9) == 12 && _Alignof (struct b9) == 4 && __builtin_offsetof (struct b9, b) == 4, "");
struct c0 { char a; long long b : 3; char c; };
_Static_assert (sizeof (struct c0) == 4 && _Alignof (struct c0) == 4 && __builtin_offsetof (struct c0, c) == 2, "");
struct c1 { int a; long long b : 40; char c; };
_Static_assert (sizeof (struct c1) == 12 && _Alignof (struct c1) == 4 && __builtin_offsetof (struct c1, c) == 9, "");
struct c2 { int a : 20; long long b : 40; int c : 9; };
_Static_assert (sizeof (struct c2) == 12 && _Alignof (struct c2) == 4, "");
struct c3 { int a : 30; long long b : 34; char c; };
_Static_assert (sizeof (struct c3) == 12 && _Alignof (struct c3) == 4 && __builtin_offsetof (struct c3, c) == 8, "");
struct c4 { int a : 30; long long b : 35; char c; };
_Static_assert (sizeof (struct c4) == 12 && _Alignof (struct c4) == 4 && __builtin_offsetof (struct c4, c) == 9, "");
struct c5 { char a; long long : 0; char c; };
_Static_assert (sizeof (struct c5) == 5 && _Alignof (struct c5) == 1 && __builtin_offsetof (struct c5, c) == 4, "");
struct c6 { char a; int : 0; long b : 31; long d : 2; };
_Static_assert (sizeof (struct c6) == 12 && _Alignof (struct c6) == 4, "");
struct c7 { char a; long long : 7; char c; };
_Static_assert (sizeof (struct c7) == 3 && _Alignof (struct c7) == 1 && __builtin_offsetof (struct c7, c) == 2, "");
union c8 { char a; long long b : 7; };
_Static_assert (sizeof (union c8) == 4 && _Alignof (union c8) == 4, "");
struct __attribute__ ((packed)) c9 { char a : 3; long long b : 50; char c; };
_Static_assert (sizeof (struct c9) == 8 && _Alignof (struct c9) == 1 && __builtin_offsetof (struct c9, c) == 7, "");
struct d0 { char a; struct { char x; long long y[0]; } b; char c; };
_Static_assert (sizeof (struct d0) == 12 && _Alignof (struct d0) == 4 && __builtin_offsetof (struct d0, b) == 4 && __builtin_offsetof (struct d0, c) == 8, "");
struct d1 { char a; __attribute__ ((mode (DI))) int b; };
_Static_assert (sizeof (struct d1) == 12 && _Alignof (struct d1) == 4 && __builtin_offsetof (struct d1, b) == 4, "");
struct d2 { char a; __attribute__ ((mode (word))) int b; };
_Static_assert (sizeof (struct d2) == 8 && _Alignof (struct d2) == 4 && __builtin_offsetof (struct d2, b) == 4, "");
struct d3 { char a; __attribute__ ((mode (pointer))) int b; };
_Static_assert (sizeof (struct d3) == 8 && _Alignof (struct d3) == 4 && __builtin_offsetof (struct d3, b) == 4, "");
struct d4 { long long a; int b[]; };
_Static_assert (sizeof (struct d4) == 8 && _Alignof (struct d4) == 4 && __builtin_offsetof (struct d4, b) == 8, "");
struct d5 { char a; int b __attribute__ ((aligned)); };
_Static_assert (sizeof (struct d5) == 32 && _Alignof (struct d5) == 16 && __builtin_offsetof (struct d5, b) == 16, "");

/* 2. the types alone */
_Static_assert (sizeof (long) == 4, "");
_Static_assert (sizeof (long long) == 8, "");
_Static_assert (sizeof (void *) == 4, "");
_Static_assert (sizeof (long double) == 12, "");
_Static_assert (__alignof__ (long long) == 8, "");
_Static_assert (_Alignof (long long) == 4, "");
_Static_assert (__alignof__ (double) == 8, "");
_Static_assert (_Alignof (double) == 4, "");
_Static_assert (__alignof__ (long double) == 4, "");
_Static_assert (_Alignof (L8) == 8, "");
_Static_assert (_Alignof (struct a1) == 4, "");
_Static_assert (__alignof__ (int (void)) == 1, "");
_Static_assert (sizeof (_BitInt (31)) == 4, "");
_Static_assert (sizeof (_BitInt (65)) == 12, "");
_Static_assert (sizeof (_BitInt (97)) == 16, "");
_Static_assert (_Alignof (_BitInt (65)) == 4, "");

/* 3. which types the names are, and an integer constant's */
_Static_assert (_Generic (sizeof (int), unsigned: 1, default: 0) && _Generic ((char *) 8 - (char *) 4, int: 1, default: 0), "");
_Static_assert (_Generic (2147483647, int: 1, default: 0) && _Generic (2147483648, long long: 1, default: 0), "");
_Static_assert (_Generic (0xffffffff, unsigned: 1, default: 0) && _Generic (0x100000000, long long: 1, default: 0), "");
_Static_assert (_Generic (0xffffffffffffffff, unsigned long long: 1, default: 0) && _Generic (1L, long: 1, default: 0), "");
_Static_assert (_Generic (2147483648L, long long: 1, default: 0) && _Generic (0x80000000L, unsigned long: 1, default: 0), "");
_Static_assert (_Generic (4294967296UL, unsigned long long: 1, default: 0) && _Generic (1UL << 31, unsigned long: 1, default: 0), "");
_Static_assert (_Generic (1L + 1u, unsigned long: 1, default: 0) && _Generic (1LL + 1UL, long long: 1, default: 0), "");
_Static_assert ((unsigned long) -1 == 4294967295u && (long) 4294967295u == -1 && (unsigned) (void *) -1 == 0xffffffff, "");
_Static_assert (_Generic (L'a', long: 1, default: 0) && _Generic (L"a", long *: 1, default: 0) && L'\xffffffff' < 0, "");
#if !defined __i386__ || defined __x86_64__ || defined __CHAR_UNSIGNED__ || __SIZEOF_POINTER__ != 4 || __SIZEOF_LONG__ != 4 || defined __SSE__
_Static_assert (0, "the predefined macros");
#endif
#if !__has_attribute (regparm) || __has_builtin (__atomic_load_16) || !__has_builtin (__builtin_memcpy)
_Static_assert (0, "the machine's names");
#endif
typedef __SIZE_TYPE__ size_t;
void *memcpy (void *, const void *, size_t);
size_t strlen (const char *);
size_t *where (int *x) { static size_t n; n = sizeof *x; return &n; }
_Static_assert (sizeof (char [2147483647]) == 2147483647, "");
