struct A { char c; int i; };
struct __attribute__((packed)) P { char c; int i; };
#pragma pack(push, 2)
struct Q { char c; int i; };
#pragma pack(pop)
struct R { char c; alignas(16) char d; };
enum E { e0 = 0x100000000 };
struct V : A { virtual void f(); };
static_assert(sizeof(A) == 8);
static_assert(sizeof(P) == 5 && alignof(P) == 1);
static_assert(sizeof(Q) == 6);
static_assert(sizeof(R) == 32 && alignof(R) == 16);
static_assert(sizeof(E) == 8);
static_assert(sizeof(V) == 16);
static_assert(sizeof(long double) == 16);
static_assert(sizeof(A[3]) == 24);
template<class T> struct W { T t; char c; };
static_assert(sizeof(W<double>) == 16);
