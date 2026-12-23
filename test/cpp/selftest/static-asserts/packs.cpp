#include "pack-on.h"
struct A1 { char c; int i; };
static_assert(sizeof(A1) == 6 && alignof(A1) == 2);
#include "pack-off.h"
struct A2 { char c; int i; };
static_assert(sizeof(A2) == 5 && alignof(A2) == 1);
#pragma pack(pop)
struct A3 { char c; int i; };
static_assert(sizeof(A3) == 8);
#include "pack-tmpl.h"
PACKED_TWO(B1) struct B2 { char c; int i; };
static_assert(sizeof(B1) == 6);
static_assert(sizeof(B2) == 8);
#define STR(x) #x
#define PACK(x) _Pragma(STR(pack(x)))
#define ID(x) x
PACK(1) struct B3 { char c; int i; }; PACK() struct B4 { char c; int i; };
static_assert(sizeof(B3) == 5);
static_assert(sizeof(B4) == 8);
ID(_Pragma("pack(4)") struct B5 { char c; double d; }; _Pragma("pack()")) struct B6 { char c; double d; };
static_assert(sizeof(B5) == 12);
static_assert(sizeof(B6) == 16);
#pragma pack(push, 1)
template<class T> struct T1 { char c; T t; struct In { char c; T t; }; };
#pragma pack(pop)
template<class T> struct T2 { char c; T t; };
#pragma pack(push, 1)
template<> struct T2<char *> { char c; char *t; };
static_assert(sizeof(T2<int>) == 8);
static_assert(sizeof(T2<char *>) == 9);
#pragma pack(pop)
static_assert(sizeof(T1<int>) == 5);
static_assert(sizeof(T1<long>::In) == 9);
namespace n {
#pragma pack(push, 1)
struct C1 { char c; int i; };
}
struct C2 { char c; int i; };
#pragma pack(pop)
static_assert(sizeof(n::C1) == 5);
static_assert(sizeof(C2) == 5);
struct C3 { char c;
#pragma pack(push, 1)
  int i; struct In { char c; int i; } n;
#pragma pack(pop)
  int j; };
static_assert(sizeof(C3) == 20);
static_assert(sizeof(C3::In) == 5);
struct C4 { char c; int i;
#pragma pack(1)
};
struct C5 { char c; int i;
#pragma pack()
};
static_assert(sizeof(C4) == 5);
static_assert(sizeof(C5) == 8);
void f() {
#pragma pack(push, 1)
  struct L1 { char c; int i; };
#pragma pack(pop)
  struct L2 { char c; int i; };
static_assert(sizeof(L1) == 5);
static_assert(sizeof(L2) == 8);
}
#define ONE 1
#pragma pack(ONE)
struct D1 { char c; int i; };
static_assert(sizeof(D1) == 8);
#pragma pack(push, 1)
#pragma pack(pop, 2)
struct D2 { char c; int i; };
static_assert(sizeof(D2) == 5);
#pragma pack(pop, nosuch)
#pragma pack(push, 2, x)
struct D3 : D1 { char k; long m; };
static_assert(sizeof(D3) == 18 && alignof(D3) == 2);
struct D4 { char c; alignas(32) char d; };
static_assert(sizeof(D4) == 4);
#pragma pack(pop, x)
struct D5 : D3 { long m; };
static_assert(sizeof(D5) == 32);
#pragma pack()
// a base, a table pointer and a virtual base are lowered as a member is; an empty base is not
namespace q {
struct B4 { int i; };
struct B8 { long l; };
struct E {};
struct alignas(8) EA {};
struct V { virtual void f (); };
struct alignas (16) X16 { char c; };
#pragma pack(push, 1)
struct b1 : B4 { char c; };
struct b2 : E, B4 { char c; };
struct b3 : EA { char c; };
struct b4 { char c; virtual void f (); };
struct b5 : V { char c; };
struct b6 : virtual B4 { char c; };
struct b7 : B4, B8 { char c; };
struct alignas (8) b8 { char c; int i; };
struct b9 { [[no_unique_address]] EA e; char c; };
struct b10 : b4, B8 { };
struct c1 : B4 { char c; long l; };
union c2 { char c; int i; };
struct c3 { X16 x; char c; };
struct c4 { char c; X16 x; };
struct c5 { char c; int a[3]; };
struct c6 : X16 { char c; };
struct c7 : virtual B8, B4 { char c; };
struct c8 { alignas (4) char c; int i; };
struct c9 { char c; union { int i; char d; };
struct { long l; } n; };
struct c10 {};
struct c11 : b1, B4 {};
#pragma pack(pop)
#pragma pack(push, 4)
struct d1 : B8 { char c; };
struct d2 { char c; virtual void f (); };
struct d3 : virtual B8 { char c; };
struct d4 : E, EA { char c; };
struct d5 { char c; double d; };
struct d6 : EA {};
struct d7 : V { char c; };
#pragma pack(pop)
struct e1 : d1 { long m; };
struct e2 : b3 { long m; };
static_assert(sizeof(b1) == 5 && alignof(b1) == 1);
static_assert(sizeof(b2) == 5 && alignof(b2) == 1);
static_assert(sizeof(b3) == 8 && alignof(b3) == 8);
static_assert(sizeof(b4) == 9 && alignof(b4) == 1);
static_assert(sizeof(b5) == 9 && alignof(b5) == 1);
static_assert(sizeof(b6) == 13 && alignof(b6) == 1);
static_assert(sizeof(b7) == 13 && alignof(b7) == 1);
static_assert(sizeof(b8) == 8 && alignof(b8) == 8);
static_assert(sizeof(b9) == 8 && alignof(b9) == 8);
static_assert(sizeof(b10) == 17 && alignof(b10) == 1);
static_assert(sizeof(c1) == 13 && alignof(c1) == 1);
static_assert(sizeof(c2) == 4 && alignof(c2) == 1);
static_assert(sizeof(c3) == 17 && alignof(c3) == 1);
static_assert(sizeof(c4) == 17 && alignof(c4) == 1);
static_assert(sizeof(c5) == 13 && alignof(c5) == 1);
static_assert(sizeof(c6) == 17 && alignof(c6) == 1);
static_assert(sizeof(c7) == 21 && alignof(c7) == 1);
static_assert(sizeof(c8) == 5 && alignof(c8) == 1);
static_assert(sizeof(c9) == 13 && alignof(c9) == 1);
static_assert(sizeof(c10) == 1 && alignof(c10) == 1);
static_assert(sizeof(c11) == 9 && alignof(c11) == 1);
static_assert(sizeof(d1) == 12 && alignof(d1) == 4);
static_assert(sizeof(d2) == 12 && alignof(d2) == 4);
static_assert(sizeof(d3) == 20 && alignof(d3) == 4);
static_assert(sizeof(d4) == 8 && alignof(d4) == 8);
static_assert(sizeof(d5) == 12 && alignof(d5) == 4);
static_assert(sizeof(d6) == 8 && alignof(d6) == 8);
static_assert(sizeof(d7) == 12 && alignof(d7) == 4);
static_assert(sizeof(e1) == 24 && alignof(e1) == 8);
static_assert(sizeof(e2) == 16 && alignof(e2) == 8);
}
