// cpp-census-1225: a braced list for T (&)[N] and T (&&)[N], [over.ics.rank]/3.2.3
extern "C" int printf(const char*,...);
template<class T,int N>constexpr int f(T(&)[N]){return 1;}template<class T,int N>constexpr int f(T(&&)[N]){return 2;}
template<class T,int N>[[nodiscard]]constexpr int h(T(&a)[N])noexcept(sizeof(T)>1){return 1;}template<class T,int N>[[nodiscard]]constexpr int h(T(&&a)[N])noexcept(sizeof(T)>1){return 2;}
int g(int(&)[3]){return 1;}int g(int(&&)[3]){return 2;}int k(const int(&)[3]){return 3;}int k(int(&&)[3]){return 4;}
constexpr auto t=h({3,1,2});
int main(){int a[3]{};const int c[3]{};printf("%d%d%d%d%d\n",f({3,1,2}),f(a),f(c),f("abc"),f(static_cast<int(&&)[3]>(a)));printf("%d%d%d%d%d\n",g({3,1,2}),g(a),k({1,2,3}),k(c),k(a));printf("%d%d\n",t,h("abc"));}
