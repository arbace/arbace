/* A vector of 32 bytes where a function of the unit is given AVX: gcc passes it in a ymm register, rustc c2r's structure of it on the stack; without AVX both on the
   stack (object-by-class-same.c; doc/core/SPEC.md §15.67). Arbace's own, EPL-1.0. */
/* c2r-refused: the function wide, a vector by value that gcc passes in registers of sse and sseup and sseup and sseup, rustc on the stack */
/* c2r-refused: the function held, a struct by value that gcc passes in registers of sse and sseup */
/* c2r-refused: the function made, a vector by value */
/* c2r-printed: two */
/* c2r-mutant: by-class */
#define AVX __attribute__((__target__("avx")))
typedef int eight __attribute__((__vector_size__(32)));
struct one { eight v; };
struct both { eight a, b; };
AVX int wide(int x, eight v) { return v[7] * x + v[0]; }
AVX int held(struct one s, int x) { return s.v[1] * x; }
AVX eight made(int x) { eight v = { x, 0, 0, 0, 0, 0, 0, 3 }; return v; }
AVX int two(int x, struct both s) { return s.a[1] * x + s.b[2]; }
