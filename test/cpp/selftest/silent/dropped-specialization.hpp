// a header whose X(T), a type for g++ and clang++, the code generator can not fold: the declarations that name it are dropped
extern "C" int printf(const char*,...);template<class T,int N>struct Ar{T a[N];};template<class A,class T>struct Sel{using t=T;};
#define WW Ar<int,[]{int s=0;for(int i=0;i<3;i++)s+=i;return s;}()>
#define X(T) Sel<WW,T>::t
template<class T>struct S{static constexpr int v=1;};template<>struct S<X(int)>{static constexpr int v=2;};template<class T>struct S<Ar<T,sizeof(WW)>>{static constexpr int v=3;};template<class T>constexpr int vt=1;template<>constexpr int vt<X(int)> =2;
