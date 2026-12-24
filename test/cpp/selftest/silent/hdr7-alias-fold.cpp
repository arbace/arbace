// cpp-headers-7-1224: a58e's al.cpp of its reading of 9a2d8ea7c3, a function template whose return type is an alias template
// that folds, `An<T...>` of `decltype((T() && ...))`, (... || T()), (T{} + ...), (typename K<T>::t() + ...), and of two
// arguments, `An<T, T>`, expanded: the dependent decltype (Itanium 5.1.5.3's DT, clang's for an instantiation-dependent
// operand), DTfraacvT__EE, DTaacvT__EcvS0__EE; g++ 15.2's and clang++ 23's names (NAME.names) and output, alike (main's runs,
// 2026-12-24). Before, the type the analysis gave, `_Z2a1IJiiEEDpT_S1_` (the pack's expansion) and `_Z2b1IiEbT_` (bool).
extern "C" int printf(const char*,...);
template<class T>struct K{static T v;using t=T;};
template<class...T>using An=decltype((T()&&...));template<class...T>using Or=decltype((...||T()));template<class...T>using Cm=decltype((T(),...));template<class...T>using Bn=decltype((T()+...+1));template<class...T>using Ty=decltype((typename K<T>::t()+...));template<class...T>using Sz=decltype((sizeof(T)+...));template<class...T>using Vv=decltype((K<T>::v+...));template<class...T>using Dp=decltype((T{}+...));template<int...I>using In=decltype((I+...));
template<class...T>An<T...>a1(T...){return true;}template<class...T>Or<T...>a2(T...){return true;}template<class...T>Bn<T...>a4(T...){return 4;}template<class...T>Ty<T...>a5(T...){return 5;}template<class...T>Sz<T...>a6(T...){return 6;}template<class...T>int*a7(T...){return nullptr;}template<class...T>Dp<T...>a8(T...){return 8;}template<int...I>In<I...>a9(){return 9;}
template<class T>An<T,T>b1(T){return true;}template<class T>Or<T,int>b2(T){return true;}template<class T>Bn<T,T>b4(T){return 4;}template<class T>Dp<T,char>b8(T){return 8;}template<class T>An<>c1(T){return true;}template<class T>Sz<T,T*>b6(T){return 6;}
template<class...T>void c3(T...t,Bn<T...>*p=nullptr){printf("%d\n",(int)sizeof(*p));}template<class T,class...U>Bn<T,U...>c4(T,U...){return 1;}
int main(){printf("%d %d %d %d %d %d %d %d\n",a1(1,2),a2(1,2),a4(1,'a'),a5(1,2),(int)a6(1,2),a7(1,2)==nullptr,a8(1,2),a9<1,2>());printf("%d %d %d %d %d %d\n",b1(1),b2(1),b4(1),b8(1),c1(1),(int)b6(1));c3<int,long>(1,2);}
