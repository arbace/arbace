// cpp-alignas-1224: an alignment by any constant expression, sizeof without parentheses first (g++.dg cpp2a/bit-cast12.C had lost the member:
// "too many initializers"). g++ 15.2 and clang++ 23.1.5 take each line.
// std: gnu++23
// judged: all
int x; struct Q { long l; }; Q qq; template <int N> struct I { static constexpr int v = N; };
struct A0 { char a; alignas(sizeof 0) int b; }; A0 a0 = {1, 2}; static_assert(alignof(A0) == 4);
struct A1 { char a; alignas(sizeof x) int b; }; A1 a1 = {1, 2}; static_assert(alignof(A1) == 4);
struct A2 { char a; alignas(-1 + 5) int b; }; A2 a2 = {1, 2}; static_assert(alignof(A2) == 4);
struct A3 { char a; alignas(alignof(int) * 2) int b; }; A3 a3 = {1, 2}; static_assert(alignof(A3) == 8);
struct A4 { char a; alignas(sizeof(int) + sizeof 0) int b; }; A4 a4 = {1, 2}; static_assert(alignof(A4) == 8);
struct A5 { char a; alignas(sizeof 'a' * 8) int b; }; A5 a5 = {1, 2}; static_assert(alignof(A5) == 8);
struct A6 { char a; alignas(sizeof -1) int b; }; A6 a6 = {1, 2}; static_assert(alignof(A6) == 4);
struct A7 { char a; alignas(sizeof qq.l) int b; }; A7 a7 = {1, 2}; static_assert(alignof(A7) == 8);
struct A8 { char a; alignas(sizeof 0ull) int b; }; A8 a8 = {1, 2}; static_assert(alignof(A8) == 8);
struct A9 { char a; alignas(sizeof(int) * 2 / 2) int b; }; A9 a9 = {1, 2}; static_assert(alignof(A9) == 4);
struct B0 { char a; alignas(I<8>::v) int b; }; B0 b0 = {1, 2}; static_assert(alignof(B0) == 8);
struct B1 { char a; alignas(1 ? 16 : 8) int b; }; B1 b1 = {1, 2}; static_assert(alignof(B1) == 16);
struct B2 { char a; alignas(sizeof(int[4])) int b; }; B2 b2 = {1, 2}; static_assert(alignof(B2) == 16);
struct B3 { char a; alignas(sizeof (0)) int b; }; B3 b3 = {1, 2}; static_assert(alignof(B3) == 4);
struct B4 { char a; alignas(sizeof (x) << 1) int b; }; B4 b4 = {1, 2}; static_assert(alignof(B4) == 8);
struct B5 { char a; alignas(sizeof "abcdefg") int b; }; B5 b5 = {1, 2}; static_assert(alignof(B5) == 8);
struct B6 { char a; alignas(sizeof sizeof 0) int b; }; B6 b6 = {1, 2}; static_assert(alignof(B6) == 8);
struct B7 { char a; alignas((int)8) int b; }; B7 b7 = {1, 2}; static_assert(alignof(B7) == 8);
struct B9 { char a; alignas(0x10) int b; }; B9 b9 = {1, 2}; static_assert(alignof(B9) == 16);
struct C0 { char a; alignas(0b1000) int b; }; C0 c0 = {1, 2}; static_assert(alignof(C0) == 8);
struct C1 { char a; alignas(1'6) int b; }; C1 c1 = {1, 2}; static_assert(alignof(C1) == 16);
struct C2 { char a; alignas(010) int b; }; C2 c2 = {1, 2}; static_assert(alignof(C2) == 8);
struct C3 { char a; alignas('\x08') int b; }; C3 c3 = {1, 2}; static_assert(alignof(C3) == 8);
struct C4 { char a; alignas(sizeof(Q::l)) int b; }; C4 c4 = {1, 2}; static_assert(alignof(C4) == 8);
struct C5 { char a; alignas(sizeof *"a" + 3) int b; }; C5 c5 = {1, 2}; static_assert(alignof(C5) == 4);
struct C6 { char a; __attribute__((aligned(sizeof 0ll))) int b; }; C6 c6 = {1, 2}; static_assert(alignof(C6) == 8);
