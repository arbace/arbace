/* An object aligned less than its type (GNU's `aligned` on the variable): gcc 15.2 takes the variable's own number, of several the largest; a Rust static is never aligned less than its type, and the
   section it stands in would be aligned more than C's. Such an object is the C shim's (doc/core/SPEC.md §15.20), but a structure without an initializer: bytes of its own alignment. Each access is an unaligned one, wherever the object is, and so is each through any pointer to its type, so what hands its address on, a function or a table, is the Rust's. One of the type's number, of a larger one, or of none is the Rust's. Judged against
   gcc's object with object-align-less.main.c. Arbace's own. */
/* c2r-statics: apart lows odd word */
/* c2r-text: pub static mut yard: c2r_rt::Align4096<[u8; 16384]> = c2r_rt::Align4096([0; 16384]); */
/* c2r-text: static mut inner: c2r_rt::Align16<[u8; 64]> */
/* c2r-text: pub static mut two: c2r_rt::Align32<[u8; 64]> */
/* c2r-text: static mut word: [u8; 8]; */
/* c2r-text: *(&raw mut word as *mut i64 as *const c2r_rt::Unaligned<i64>) */
/* c2r-text:     } as *mut u8 as *mut i32; */
/* c2r-text: .of as *mut u8 as *mut i32, v.wrapping_add(1)) */
/* c2r-mutant: under-align */
/* c2r-mutant: under-bytes */
/* c2r-mutant: under-plain */
/* c2r-text: (*(c2r_a1 as *mut c2r_rt::Unaligned<i32>)).0 = c2r_o3 */
/* c2r-text: ) as *mut c2r_rt::Unaligned<u8> */
/* c2r-text: (*(&raw mut (*at_pier.0).a[(i & 63) as usize] as *mut c2r_rt::Unaligned<u8>)).0 = ( */
/* c2r-mutant: under-type */
/* c2r-mutant: under-bound */
/* c2r-mutant: under-member */
/* c2r-mutant: under-declared */
struct block { char a[64]; } __attribute__((aligned(64)));
/* (a section of its own, whose alignment gcc's object says: the judge holds it) */
struct page { char a[4096]; } __attribute__((aligned(16384)));
__attribute__((used, section(".data..apart"))) struct page apart __attribute__((aligned(4096))) = { "page" };
struct block low __attribute__((aligned(16)));
struct block lows[2] __attribute__((aligned(16))) = { { "one" }, { "two" } };
struct block two __attribute__((aligned(16))) __attribute__((aligned(32)));
static struct block inner __attribute__((aligned(16)));
long word __attribute__((aligned(2))) = 5;
struct block same __attribute__((aligned(64)));
struct block bare;
struct block more __attribute__((aligned(256)));
_Alignas(64) struct block strict;
/* (a declaration without the attribute, before it or after, gives the type's) */
extern struct block first __attribute__((aligned(8)));
struct block first;
struct block later __attribute__((aligned(8)));
extern struct block later;

int put(int i, char c) { inner.a[i] = c; low.a[i] = c + 1; two.a[i] = c + 2; same.a[i] = c + 3; bare.a[i] = c + 4; more.a[i] = c + 5; strict.a[i] = c + 6; first.a[i] = c + 7; later.a[i] = c + 8; return inner.a[i]; }
long sum(int i) { word++; return word * 1000 + inner.a[i] + low.a[i] + lows[1].a[i] + two.a[i] + same.a[i] + bare.a[i] + more.a[i] + strict.a[i] + first.a[i] + later.a[i]; }
long numbers(void) { return _Alignof(low) * 1000000L + _Alignof(two) * 10000 + _Alignof(word) * 1000 + _Alignof(more); }
/* an asm statement's output, stored in a member of such an object */
struct tag { int n, of; } __attribute__((aligned(32)));
struct tag tag __attribute__((aligned(4), section(".data..tag")));
int mark(int v) { __asm__("" : "=r"(tag.of) : "0"(v)); return tag.of + tag.n; }
/* a member's address, kept and written through, and handed to a function that is put in its place */
static inline void set(int *p, int v) { *p = v; }
unsigned long pin(int v) { int *p = &tag.n; *p = v; set(&tag.of, v + 1); return (unsigned long)&tag & 31; }
/* its address has no more zero bits than its own number gives: no reader may take the type's for them */
__attribute__((section(".data..odd"))) long lead[2] __attribute__((aligned(16))) = { 1, 2 };
__attribute__((section(".data..odd"))) struct block odd __attribute__((aligned(16))) = { "odd" };
unsigned long low_bits(void) { return (unsigned long)&odd & 63; }
unsigned long at(long i) { return (unsigned long)&odd + (i & 63); }
/* zero: in a section of its own, in none, and in another object's initializer; its address kept in a pointer to the type, and accessed where it is taken */
__attribute__((used, section(".data..yard"))) struct page yard __attribute__((aligned(4096)));
static struct block pier __attribute__((aligned(16)));
static struct block *const at_pier = &pier;
char press(long i, char c) { (&yard)->a[i] += c; return ((char *)&yard)[i]; }
char stow(long i, char c) { struct page *p = &yard; p->a[i] += c; at_pier->a[i & 63] += c; return ((char *)&yard)[i] + ((struct block *)&pier)->a[i & 63]; }
unsigned long yard_bits(void) { return (unsigned long)&yard & 16383; }
