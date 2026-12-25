// cpp-headers-7-1224: a58e's fo.h and fo1.cpp of its reading of 9a2d8ea7c3 as one unit (its two units' link test held by the
// names): folds in a trailing decltype of function parameters, of a member template's and an NTTP pack's, in a parameter's
// type, an alias template's, `All<T...>` and `All<T, int>`, and a comma beside a fold; g++ 15.2's and clang++ 23's names
// (NAME.names) and output, alike (main's runs, 2026-12-24).
extern "C" int printf(const char*,...);
struct V{int v;};inline V operator+(V a,V b){return {a.v+b.v};}inline long operator+(V a,int b){return a.v+b;}inline bool operator&&(V a,V b){return a.v&&b.v;}inline V operator,(V a,V b){return {a.v*10+b.v};}
template<class...T>auto a1(T...t)->decltype((t+...));template<class...T>auto a2(T...t)->decltype((...+t));template<class...T>auto a3(T...t)->decltype((t+...+0));template<class...T>auto a4(T...t)->decltype((0+...+t));
template<class...T>auto a5(T...t)->decltype((t&&...));template<class...T>auto a6(T...t)->decltype((t||...));template<class...T>auto a7(T...t)->decltype((t,...));template<class...T>auto a8(T...t)->decltype((...,t));
template<class...T>auto b1(T&&...t)->decltype(((t.v)+...));template<class...T>auto b2(T*...t)->decltype(((*t)*...*1));template<class...T>auto b3(T...t)->decltype((t<<...));template<class...T>auto b4(T...t)->decltype((...-t));
template<class...T>int c1(decltype((T()+...))x,T...);
template<class...T>struct Li{template<class...U>static auto f(U...u)->decltype((u+...));auto g(T...t)->decltype((t+...));};template<int...I>auto d1()->decltype((I+...));template<int...I>auto d2()->decltype((...*I),(1-...-I));
template<class...T>using All=decltype((T()+...));template<class...T>All<T...>e1(T...);template<class T>All<T,int>e2(T);template<class...T>auto h1(T...t)->decltype((int(t)+...),(t+...));
template<class...T>auto a1(T...t)->decltype((t+...)){return (t+...);}template<class...T>auto a2(T...t)->decltype((...+t)){return (...+t);}template<class...T>auto a3(T...t)->decltype((t+...+0)){return (t+...+0);}template<class...T>auto a4(T...t)->decltype((0+...+t)){return (0+...+t);}
template<class...T>auto a5(T...t)->decltype((t&&...)){return (t&&...);}template<class...T>auto a6(T...t)->decltype((t||...)){return (t||...);}template<class...T>auto a7(T...t)->decltype((t,...)){return (t,...);}template<class...T>auto a8(T...t)->decltype((...,t)){return (...,t);}
template<class...T>auto b1(T&&...t)->decltype(((t.v)+...)){return ((t.v)+...);}template<class...T>auto b2(T*...t)->decltype(((*t)*...*1)){return ((*t)*...*1);}template<class...T>auto b3(T...t)->decltype((t<<...)){return (t<<...);}template<class...T>auto b4(T...t)->decltype((...-t)){return (...-t);}
template<class...T>int c1(decltype((T()+...))x,T...){return (int)x;}
template<class...T>template<class...U>auto Li<T...>::f(U...u)->decltype((u+...)){return (u+...);}template<class...T>auto Li<T...>::g(T...t)->decltype((t+...)){return (t+...);}template<int...I>auto d1()->decltype((I+...)){return (I+...);}template<int...I>auto d2()->decltype((...*I),(1-...-I)){return (1-...-I);}
template<class...T>All<T...>e1(T...t){return (t+...);}template<class T>All<T,int>e2(T t){return t+1;}template<class...T>auto h1(T...t)->decltype((int(t)+...),(t+...)){return (t+...);}

void own(){V v{1},w{2},x{3};const V c{5};int i=6;const long l=7;printf("%d %d %d %d %d %d %d\n",a1(1,'a'),a1(v,w,x).v,(int)a2(1,2l),(int)a3(v),a3(),a4((short)1,(short)2),a4());printf("%d%d%d%d%d %d %d %d %d\n",a5(true,1),a5(),a5(v,w),a6(),a6(0,1),a7(w,v).v,a7(v,w,x).v,a8(v,w,x).v,0);a7();
printf("%d %d %d %d %d %d %d %d %d %d %d %d\n",b1(v,c),(int)b2(&i,&l),b3(1,3),(int)b4(2,2,1),c1(4,1,'a'),(int)Li<int,char>::f(1l,'b'),Li<int,int>().g(3,4),d1<1,2>(),d2<3,4>(),e1(4,5),(int)e2(6l),h1(1,'z'));}
int main() { own(); }
