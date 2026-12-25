// a header whose X(T), a type for g++ and clang++, the code generator can not fold: the declarations that name it are dropped
extern "C" int printf(const char*,...);template<class T,int N>struct Ar{T a[N];};template<class A,class T>struct Sel{using t=T;};
#define WW Ar<int,[]{int s=0;for(int i=0;i<3;i++)s+=i;return s;}()>
#define X(T) Sel<WW,T>::t
struct B{virtual int f(int){return 1;}virtual~B(){}};struct D:B{int f(X(int))override;};inline int D::f(int){return 2;}struct E:D{};struct H{E e[2];};
