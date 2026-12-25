// cpp-right-1225: a string literal operator template takes the literal as its argument, [lex.ext]/5, before an operator of (str, len) (clang++ 23; g++ 15.2 calls the latter for _m)
extern "C" int printf(const char*,...);using size_t=decltype(sizeof 0);
template<int N>struct Fixed{char s[N];constexpr Fixed(const char(&a)[N]){for(int i=0;i<N;++i)s[i]=a[i];}};template<class C,int N>struct Fx{C s[N];constexpr Fx(const C(&a)[N]){for(int i=0;i<N;++i)s[i]=a[i];}};
template<Fixed S>int operator""_p(){return printf("%s,%d\n",S.s,(int)sizeof S.s);}template<Fx S>constexpr int operator""_w(){return sizeof(S.s)*100+sizeof(S.s[0]);}
template<Fixed S>constexpr int operator""_m(){return 1;}constexpr int operator""_m(const char*,size_t n){return 100+n;}constexpr int operator""_n(const char*p,size_t n){return p[0]+n;}
template<class T>int t(T){return "in"_p+sizeof(T);}namespace n{inline namespace lit{template<Fixed S>constexpr auto operator""_s(){return S;}}}struct Z{int k;constexpr Z(const char*):k(4){}};
int main(){"abc"_p;"a""b\"c\n"_p;""_p;t(1);printf("%d %d %d\n",L"xy"_w,u8"é"_w,u"q"_w);printf("%d %d\n","abc"_m,"ab"_n);using namespace n::lit;constexpr auto z="hey"_s;static_assert(z.s[1]=='e');printf("%s\n",z.s);auto l=[]{return "lam"_p;};l();"abc"_p;}
