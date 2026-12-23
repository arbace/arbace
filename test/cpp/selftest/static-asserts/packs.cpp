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
