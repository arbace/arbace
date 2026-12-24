// cpp-layout-left-1224: the tail a [[no_unique_address]] member leaves, by g++ 15.2 (the queue's 7c2dd30ed1, 64f788ab23 and
// 8bf20127de). A class with an empty virtual base placed past its data: that base ends, for the next member, at its offset plus
// its own non-virtual size (GCC's end_of_class, eoc_nv_or_dsize): 0 for an empty class of no base (S's E), 1 for one over an
// empty base (R's F, g4's C37 with C27 over E3). clang++ 23 differs for exactly this shape, counting no empty base there (R e9,
// U e10), so an object of such a class cannot cross between the two compilers' objects; g++, the crop's judge, is followed.
// Then nua.cpp's cases (a member with a virtual base, a non-POD's tail, alignas, a [[no_unique_address]] scalar at a base's end).
namespace v {
struct E {};
struct F : E {};
struct Q : E { virtual void f() {} char c; };
struct R : Q, virtual F {};
struct TR { [[no_unique_address]] R a; char e; };
struct S : Q, virtual E {};
struct TS { [[no_unique_address]] S a; char e; };
struct U : Q, virtual F { char d; };
struct TU { [[no_unique_address]] U a; char e; };
struct DR : R { char d; };
}
static_assert(sizeof(v::R) == 16 && alignof(v::R) == 8 && __builtin_offsetof(v::TR, e) == 10);
static_assert(sizeof(v::S) == 16 && __builtin_offsetof(v::TS, e) == 9);
static_assert(sizeof(v::U) == 16 && __builtin_offsetof(v::TU, e) == 11);
static_assert(sizeof(v::DR) == 16 && __builtin_offsetof(v::DR, d) == 9);
// seed 4
struct E0 {};
struct E1 {};
struct E2 {};
struct E3 {};
#pragma pack(push, 2)
struct alignas(1) C0 : virtual E0 { int m0_0 __attribute__((packed)); [[no_unique_address]] double m0_1; virtual void v0(); alignas(16) E1 m0_2; };
#pragma pack(pop)
struct C1 : C0 { long double m1_0; alignas(8) E0 m1_1; char * m1_2[1]; };
#pragma pack(push, 4)
struct C2 {  };
#pragma pack(pop)
#pragma pack(push, 16)
struct C3 : virtual E0 { double m3_0[2]; long double m3_1; bool m3_2; alignas(2) char * m3_3; };
#pragma pack(pop)
#pragma pack(push, 1)
template <class T> struct alignas(32) C4_t : E2, E0, E3 { virtual void v4(); };
#pragma pack(pop)
typedef C4_t<short> C4; static_assert(sizeof(C4) > 0);
#pragma pack(push, 1)
struct __attribute__((packed)) C5 : virtual C3 { [[no_unique_address]] C3 m5_0; [[no_unique_address]] C2 m5_1[2]; };
#pragma pack(pop)
struct C6 : virtual C2 { C5 m6_0; };
struct C7 : C1 { double m7_0[3]; C6 m7_1; };
#pragma pack(push, 16)
template <class T> struct __attribute__((packed)) C8_t : E3 { T m8_0; E3 m8_1[3]; };
#pragma pack(pop)
typedef C8_t<long> C8; static_assert(sizeof(C8) > 0);
#pragma pack(push, 4)
struct C9 {  };
#pragma pack(pop)
#pragma pack(push, 2)
struct C10 : virtual E3 { C7 m10_0; long m10_1; [[no_unique_address]] char * m10_2; };
#pragma pack(pop)
struct alignas(4) C11 { E1 m11_0; int m11_1; };
#pragma pack(push, 4)
struct C12 : E0, C6 { [[no_unique_address]] C8 m12_0; virtual void v12(); };
#pragma pack(pop)
struct __attribute__((packed)) C13 : C4, C10, C8 { short m13_0; bool m13_1[1]; long m13_2; };
struct C14 : E3 { C12 m14_0; double m14_1; };
#pragma pack(push, 1)
struct C15 : C12, C10, C9 { C3 m15_0; int & m15_1; int m15_2; double m15_3; };
#pragma pack(pop)
#pragma pack(push, 1)
struct C16 : C6 { E1 m16_0; };
#pragma pack(pop)
#pragma pack(push, 2)
struct C17 { C3 m17_0[1]; };
#pragma pack(pop)
#pragma pack(push, 2)
struct C18 : C16 { C10 m18_0; };
#pragma pack(pop)
#pragma pack(push, 1)
struct C19 : C14, E1, C15 {  };
#pragma pack(pop)
struct C20 : E1, C17 { bool m20_0 __attribute__((packed)); };
#pragma pack(push, 1)
struct alignas(16) C21 { int & m21_0 __attribute__((packed)); };
#pragma pack(pop)
#pragma pack(push, 8)
struct C22 : virtual C20 { short m22_0; C21 m22_1; };
#pragma pack(pop)
struct C23 : C15, virtual E2 { double m23_0; C14 m23_1; virtual void v23(); };
#pragma pack(push, 2)
template <class T> struct C24_t { T m24_0; };
#pragma pack(pop)
typedef C24_t<int> C24; static_assert(sizeof(C24) > 0);
struct C25 { char m25_0; C16 m25_1; char m25_2; long m25_3; };
#pragma pack(push, 1)
struct alignas(2) C26 : C19 { C23 m26_0[1]; };
#pragma pack(pop)
#pragma pack(push, 1)
template <class T> struct C27_t : E3 {  };
#pragma pack(pop)
typedef C27_t<short> C27; static_assert(sizeof(C27) > 0);
struct __attribute__((packed)) C28 : C18, virtual C27, C24 { short m28_0; int & m28_1; int & m28_2; };
#pragma pack(push, 1)
struct C29 : C26, C25, C16 { long m29_0[3]; };
#pragma pack(pop)
#pragma pack(push, 4)
struct C30 { C20 m30_0[2]; virtual void v30(); bool m30_1; alignas(4) long double m30_2; long double m30_3 __attribute__((packed)); };
#pragma pack(pop)
#pragma pack(push, 8)
struct __attribute__((packed)) C31 { [[no_unique_address]] float m31_0; };
#pragma pack(pop)
#pragma pack(push, 8)
template <class T> struct C32_t { [[no_unique_address]] T m32_0; int & m32_1; double m32_2; };
#pragma pack(pop)
typedef C32_t<short> C32; static_assert(sizeof(C32) > 0);
#pragma pack(push, 8)
struct alignas(16) C33 { [[no_unique_address]] E0 m33_0; };
#pragma pack(pop)
#pragma pack(push, 4)
struct C34 : C23 { virtual void v34(); [[no_unique_address]] long m34_0 __attribute__((packed)); };
#pragma pack(pop)
#pragma pack(push, 1)
struct C35 : virtual C33 { [[no_unique_address]] C34 m35_0; virtual void v35(); [[no_unique_address]] char m35_1 __attribute__((packed)); };
#pragma pack(pop)
#pragma pack(push, 8)
struct __attribute__((packed)) C36 : C28 { [[no_unique_address]] short m36_0; [[no_unique_address]] double m36_1; C35 m36_2; };
#pragma pack(pop)
struct C37 : E1, C34, C28 { alignas(32) float m37_0; };
struct TC37 { [[no_unique_address]] C37 a; char e; };
#pragma pack(push, 2)
struct K11 : virtual C37 { char c; };
#pragma pack(pop)
struct TK11 { [[no_unique_address]] K11 a; char e; };
struct __attribute__((packed)) PK11 { [[no_unique_address]] float m0; E2 m1; [[no_unique_address]] K11 m2; };
static_assert(sizeof(C37) == 1184 && alignof(C37) == 32);
static_assert(__builtin_offsetof(TC37, e) == 1157);
static_assert(sizeof(K11) == 1168 && alignof(K11) == 2);
static_assert(__builtin_offsetof(TK11, e) == 1167);
static_assert(sizeof(PK11) == 1174);
namespace n {
struct V1 { char v; };
struct A1 : virtual V1 { int x; char c; char d; };
struct B1 { [[no_unique_address]] A1 a; char e; };
struct B1L { char e; [[no_unique_address]] A1 a; };
struct __attribute__((packed)) B1P { [[no_unique_address]] A1 a; char e; };
struct B1N { [[no_unique_address]] A1 a; };
#pragma pack(push, 2)
struct V2 { char v; };
struct A2 : virtual V2 { int x; char c; };
struct B2 { char p; [[no_unique_address]] A2 a; };
struct B2E { char p; [[no_unique_address]] A2 a; char e; };
#pragma pack(pop)
struct A3 { A3() {} long x; char c; };
struct B3 { [[no_unique_address]] A3 a; char e; };
struct B3N { char p; [[no_unique_address]] A3 a; };
struct alignas(16) A4 { A4() {} int x; char c; };
struct B4 { [[no_unique_address]] A4 a; char e; };
struct alignas(2) A5 : virtual V1 { int x; char c; };
struct B5 { [[no_unique_address]] A5 a; char e; };
struct N1 { int i; [[no_unique_address]] char c; };
struct D1 : N1 { char d; };
struct N2 { int i; [[no_unique_address]] short s; };
struct D2 : N2 { char d; };
struct N3 { [[no_unique_address]] int i; char c; };
struct D3 : N3 { char d; };
struct N4 { long l; [[no_unique_address]] char c; [[no_unique_address]] char c2; };
struct D4 : N4 { short d; };
struct M1 { [[no_unique_address]] N1 n; char d; };
}
static_assert(sizeof(n::A1) == 16 && alignof(n::A1) == 8);
static_assert(sizeof(n::B1) == 16 && alignof(n::B1) == 8 && __builtin_offsetof(n::B1, e) == 15);
static_assert(sizeof(n::B1L) == 24 && __builtin_offsetof(n::B1L, a) == 8);
static_assert(sizeof(n::B1P) == 16 && alignof(n::B1P) == 8 && __builtin_offsetof(n::B1P, e) == 15);
static_assert(sizeof(n::B1N) == 16);
static_assert(sizeof(n::A2) == 14 && alignof(n::A2) == 2);
static_assert(sizeof(n::B2) == 16 && __builtin_offsetof(n::B2, a) == 2);
static_assert(sizeof(n::B2E) == 18 && __builtin_offsetof(n::B2E, e) == 16);
static_assert(sizeof(n::A3) == 16);
static_assert(sizeof(n::B3) == 16 && __builtin_offsetof(n::B3, e) == 9);
static_assert(sizeof(n::B3N) == 24 && __builtin_offsetof(n::B3N, a) == 8);
static_assert(sizeof(n::A4) == 16);
static_assert(sizeof(n::B4) == 16 && __builtin_offsetof(n::B4, e) == 5);
static_assert(sizeof(n::A5) == 16 && alignof(n::A5) == 8);
static_assert(sizeof(n::B5) == 16 && __builtin_offsetof(n::B5, e) == 14);
static_assert(sizeof(n::D1) == 8 && __builtin_offsetof(n::D1, d) == 5);
static_assert(sizeof(n::D2) == 8 && __builtin_offsetof(n::D2, d) == 6);
static_assert(sizeof(n::D3) == 8 && __builtin_offsetof(n::D3, d) == 5);
static_assert(sizeof(n::D4) == 16 && __builtin_offsetof(n::D4, d) == 10);
static_assert(sizeof(n::M1) == 8 && __builtin_offsetof(n::M1, d) == 5);
