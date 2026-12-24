// sizes-1224: sizes and alignments past g++ 15.2's largest, an error at each line that ends in `// error` (static-asserts.ae).
alignas(536870912) char a0; // error
alignas(4294967296) char a1; // error
alignas(4294967304ul) char a2; // error
alignas(0x18) char a3; // error
struct alignas(536870912) A4 {}; // error
struct A5 { alignas(1073741824) char c; }; // error
__attribute__((aligned(536870912))) char a6; // error
__attribute__((aligned(4294967304))) char a7; // error
struct A8 { char c __attribute__((aligned(24))); }; // error
typedef int a9 __attribute__((aligned(48))); // error
struct __attribute__((aligned(48))) A10 {}; // error
void f() { alignas(536870912) static int x; } // error
struct S0 { char a[4611686018427387904]; char b[4611686018427387904]; }; // error
