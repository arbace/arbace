// cpp-headers-6-1224 (a58e's reading, loud): a braced list deducing `T (&&)[N]` whose element type was given explicitly, its
// elements converted to it ([temp.arg.explicit]/7 with [temp.deduct.call]/1: `f<long>({1, 2})`), and a nested list deducing both
// bounds of `T (&&)[N][M]`; a58e's x-a2 lines (g++ 15.2's and clang++'s output alike), the pointers' and the closure's beside
// them. Before, "no viable function among 0 for 1 arguments".
extern "C" int printf(const char *, ...);
#define P(n,...) printf("%lld %s\n",(long long)(__VA_ARGS__),n)
template<class T,class U> constexpr bool same=false;template<class T> constexpr bool same<T,T> =true;
typedef decltype(sizeof 0) size_t;template<class T,size_t N>int f(T(&&)[N]){return N*100+sizeof(T);}template<class T,size_t N>int g(const T(&)[N]){return N*100+sizeof(T);}template<class T,size_t N,size_t M>int h(T(&&)[N][M]){return N*10+M;}template<class T,size_t N>int s(T(&)[N]){return 1;}template<class T,size_t N>int s(T(&&)[N]){return 2;}template<class T>int k(T(&&)[3]){return sizeof(T);}template<size_t N>int w(int(&&a)[N]){int r=0;for(int x:a)r=r*10+x;return r;}template<class T,size_t N>int mx(T(&&a)[N],T b){return a[0]+b;}
int main(){P("nested",h({{1,2,3},{4,5,6}}));int l[]={1,2};P("ptr",f({&l[0],&l[1]}));P("lambda size",f({[]{}}));P("explicit",f<int>({1,2,3})*1000+f<int,4>({1,2}));P("explicit long",f<long>({1,2}));}
