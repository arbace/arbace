// a header whose X(T), a type for g++ and clang++, the code generator can not fold: the declarations that name it are dropped
extern "C" int printf(const char*,...);template<class T,int N>struct Ar{T a[N];};template<class A,class T>struct Sel{using t=T;};
#define WW Ar<int,[]{int s=0;for(int i=0;i<3;i++)s+=i;return s;}()>
#define X(T) Sel<WW,T>::t
struct C{int x=1;static void*operator new(X(unsigned long) n){printf("new ");return ::operator new(n);}static void operator delete(X(void*)p){printf("del ");::operator delete(p);}};
