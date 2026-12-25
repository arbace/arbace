// cpp-explicit-inst-1224: statics with destructors at namespace scope and in classes; g++ 15.2's output (clang++ 23 orders the inline ones otherwise)
extern "C" int printf(const char*,...);
struct F{int k;~F(){printf("~F%d ",k);}};struct C{int k;constexpr C(int k):k(k){}~C(){printf("~C%d ",k);}};struct G{F f;C c{1};};
F gl;static F gs;namespace n{F ga[2];const F gc{2};G gg;constinit C cc(3);inline C ic(4);namespace{F an;}}struct S{static F m;static inline F i;static inline C c{5};static F a[2];};F S::m;F S::a[2];template<class T>struct T1{static F m;static inline F i;};template<class T>F T1<T>::m;inline F gi;template<class T>F vt;
int main(){gl.k=13;gs.k=14;n::ga[1].k=15;n::an.k=16;S::m.k=17;S::i.k=18;S::a[1].k=19;T1<int>::m.k=20;T1<int>::i.k=21;gi.k=22;vt<int>.k=23;printf("main\n");}
