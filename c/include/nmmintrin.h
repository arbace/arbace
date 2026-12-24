/* Arbace's <nmmintrin.h> (c/README.md): Intel's SSE4.2 intrinsics as the Intel Intrinsics Guide names and defines them, for x86_64: C over GNU
   vector types (doc/c/SPEC.md §14; c-mm-1224), each lane's value the instruction's. */
#ifndef __ARBACE_NMMINTRIN_H
#define __ARBACE_NMMINTRIN_H
#include <smmintrin.h>
/* crc32: CRC-32C (the polynomial 0x11EDC6F41, its bits and the data's reflected), no inversion before or after */
static __inline__ __attribute__((__always_inline__)) unsigned int _mm_crc32_u8(unsigned int __c, unsigned char __v) { int __i; __c ^= __v; for (__i = 0; __i < 8; __i++) __c = __c >> 1 ^ (0x82f63b78u & (0u - (__c & 1u))); return __c; }
static __inline__ __attribute__((__always_inline__)) unsigned int _mm_crc32_u16(unsigned int __c, unsigned short __v) { return _mm_crc32_u8(_mm_crc32_u8(__c, (unsigned char)__v), (unsigned char)(__v >> 8)); }
static __inline__ __attribute__((__always_inline__)) unsigned int _mm_crc32_u32(unsigned int __c, unsigned int __v) { return _mm_crc32_u16(_mm_crc32_u16(__c, (unsigned short)__v), (unsigned short)(__v >> 16)); }
static __inline__ __attribute__((__always_inline__)) unsigned long long _mm_crc32_u64(unsigned long long __c, unsigned long long __v) { return _mm_crc32_u32(_mm_crc32_u32((unsigned int)__c, (unsigned int)__v), (unsigned int)(__v >> 32)); }
#endif
