/* { dg-do compile } */
/* { dg-options "-std=gnu23" } */
/* sizes-1224: a size past 2^63 - 1 bytes was cut to 64 bits, an alignment past 2^28 or of no power of 2 stood. */

struct at { char a[9223372036854775806]; char b; };
_Static_assert (sizeof (struct at) == 9223372036854775807);
struct past { char a[9223372036854775807]; char b; }; /* { dg-error "type 'struct past' is too large" } */
struct twice { char a[4611686018427387904]; char b[4611686018427387904]; }; /* { dg-error "type 'struct twice' is too large" } */
struct padded { char a[9223372036854775801]; int b; }; /* { dg-error "type 'struct padded' is too large" } */
union wide { char a[9223372036854775805]; int b; }; /* { dg-error "type 'union wide' is too large" } */

_Alignas (268435456) char a0;
_Static_assert (_Alignof (a0) == 268435456);
_Alignas (536870912) char a1; /* { dg-error "requested alignment '536870912' exceeds maximum 268435456" } */
_Alignas (4294967296) char a2; /* { dg-error "requested alignment '4294967296' exceeds maximum 268435456" } */
_Alignas (4294967304) char a3; /* { dg-error "requested alignment '4294967304' is not a positive power of 2" } */
_Alignas (12) char a4; /* { dg-error "requested alignment '12' is not a positive power of 2" } */
_Alignas (-8) char a5; /* { dg-error "requested alignment '-8' is not a positive power of 2" } */
_Alignas (0) char a6;
__attribute__ ((aligned (268435456))) char g0;
__attribute__ ((aligned (536870912))) char g1; /* { dg-error "requested alignment '536870912' exceeds" } */
__attribute__ ((aligned (4294967304))) char g2; /* { dg-error "requested alignment '4294967304' is not a positive power of 2" } */
struct m { _Alignas (4294967304) char a; }; /* { dg-error "requested alignment '4294967304' is not a positive power of 2" } */
struct n { char a __attribute__ ((aligned (24))); }; /* { dg-error "requested alignment '24' is not a positive power of 2" } */
typedef int t __attribute__ ((aligned (48))); /* { dg-error "requested alignment '48' is not a positive power of 2" } */

char c0[9223372036854775807];
_Static_assert (sizeof c0 == 9223372036854775807);
char c1[9223372036854775808u]; /* { dg-error "size of array 'c1' is too large" } */
int i0[2305843009213693951];
_Static_assert (sizeof i0 == 9223372036854775804);
int i1[4611686018427387904]; /* { dg-error "size of array 'i1' exceeds maximum object size '9223372036854775807'" } */
typedef char k[4294967296];
typedef k kk[4294967296]; /* { dg-error "size of array 'kk' exceeds maximum object size '9223372036854775807'" } */
unsigned long s0 = sizeof (char[18446744073709551615u]); /* { dg-error "size of unnamed array is too large" } */
unsigned long s1 = sizeof (int[4611686018427387904]); /* { dg-error "exceeds maximum object size '9223372036854775807'" } */

/* a bit-field at and past byte 2^60, whose place in bits is past 2^63 */
struct bits { char a[1152921504606846976]; int b : 3; };
_Static_assert (sizeof (struct bits) == 1152921504606846980);
struct bitspast { char a[9223372036854775804]; int b : 3; }; /* { dg-error "type 'struct bitspast' is too large" } */
