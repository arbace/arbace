/* Arbace's <mmintrin.h> (c/README.md): Intel's MMX intrinsics as the Intel Intrinsics Guide names and defines them, for x86_64: C over GNU
   vector types (doc/c/SPEC.md §14; c-mm-1224), each lane's value the instruction's. */
#ifndef __ARBACE_MMINTRIN_H
#define __ARBACE_MMINTRIN_H
typedef int __m64 __attribute__((__vector_size__(8), __may_alias__));
static __inline__ __attribute__((__always_inline__)) void _mm_empty(void) {  }
#endif
