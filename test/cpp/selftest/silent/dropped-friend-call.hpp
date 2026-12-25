// a header whose X(T), a type for g++ and clang++, the code generator can not fold: the declarations that name it are dropped
extern "C" int printf(const char*,...);template<class T,int N>struct Ar{T a[N];};template<class A,class T>struct Sel{using t=T;};
#define WW Ar<int,[]{int s=0;for(int i=0;i<3;i++)s+=i;return s;}()>
#define X(T) Sel<WW,T>::t
inline int f(int){return 1;}struct Z{int v;friend int f(X(Z),int=0){return 3;}};struct Y{Y(Z){}};inline int f(Y){return 2;}
