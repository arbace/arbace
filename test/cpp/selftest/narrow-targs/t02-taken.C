// { dg-do compile { target c++20 } }
// std: gnu++23
// cpp-narrow-targs-1224: converted constant expressions both compilers take
template <bool b> struct Z {};
enum E : bool {};
enum U { u0, u1 };
enum class S { s0, s1 };
template <E e> struct ZE {};
template <U e> struct ZU {};
template <S e> struct ZS {};
template <char c> struct C {};
template <unsigned u> struct N {};
template <int i> struct I {};
template <unsigned char c> struct UC {};
template <long l> struct L {};
template <unsigned long l> struct UL {};
template <int *p> struct IP {};
constexpr double d = 1.0;
constexpr int k2 = 2, k1 = 1;
constexpr long kl = 1;
int gv;
constexpr int *np = nullptr;
struct CI { constexpr operator int() const { return 1; } };
struct CB { constexpr operator bool() const { return true; } };
struct CD { constexpr operator double() const { return 1.0; } };
struct C2 { constexpr operator int() const { return 2; } };
struct CX { constexpr explicit operator bool() const { return true; } };
struct AM { constexpr operator int() const { return 1; }
constexpr operator long() const { return 1; } };
namespace n002 { Z<1> z; }
namespace n003 { Z<0> z; }
namespace n006 { Z<k1> z; }
namespace n011 { Z<u1> z; }
namespace n014 { Z<1L> z; }
namespace n015 { Z<(E)1> z; }
namespace n017 { Z<(bool)sizeof(int)> z; }
namespace n018 { Z<!!2> z; }
namespace n019 { Z<k2 == 2> z; }
namespace n020 { Z<CI{}> z; }
namespace n021 { Z<CB{}> z; }
namespace n027 { Z<k2 & 1> z; }
namespace n030 { ZE<(E)1> z; }
namespace n035 { ZU<u1> z; }
namespace n036 { ZU<(U)1> z; }
namespace n039 { ZS<S::s1> z; }
namespace n043 { C<100> z; }
namespace n044 { C<-128> z; }
namespace n046 { C<'\xff'> z; }
namespace n049 { C<true> z; }
namespace n050 { C<u1> z; }
namespace n053 { N<1> z; }
namespace n059 { N<~0u> z; }
namespace n061 { UC<255> z; }
namespace n065 { I<'a'> z; }
namespace n068 { I<CI{}> z; }
namespace n073 { I<u1> z; }
namespace n074 { I<kl> z; }
namespace n075 { I<sizeof(int)> z; }
namespace n078 { UL<~0ul> z; }
namespace n080 { IP<nullptr> z; }
namespace n082 { IP<&gv> z; }
namespace n083 { IP<np> z; }
namespace n084 { I<(int)2.5> z; }
namespace n086 { ZE<(E)0.5> z; }
namespace n090 { template <bool b = 2> struct Q {}; }
namespace n094 { template <class T, T t> struct Q {}; Q<bool, 1> q; }
namespace n097 { template <class T, T t> struct Q {}; Q<char, 'a'> q; }
namespace n098 { template <bool... b> struct Q {}; Q<1, 0, 1> q; }
namespace n100 { template <int n> struct R { Z<n> z; }; R<1> r; }
namespace n103 { template <class T> struct R { Z<sizeof(T)> z; }; R<char> r; }
namespace n106 { template <bool b> void f() {} void g() { f<1>(); } }
namespace n107 { template <bool b> void f() {} template <int b> void f(...) {} void g() { f<2>(0); } }
namespace n108 { template <bool b> int f(int) { return 0; } template <int n> long f(...) { return 0; } static_assert(sizeof(f<2>(0)) == 8); }
namespace n109 { template <char b> int f(int) { return 0; } template <int n> long f(...) { return 0; } static_assert(sizeof(f<300>(0)) == 8); }
namespace n112 { template <int n> concept K = requires { typename C<n>; }; static_assert(K<100> && !K<300>); }
namespace n114 { template <bool b> constexpr int v = 1; int x = v<1>; }
namespace n117 { template <bool b> struct P {}; template <> struct P<1> {}; }
namespace n121 { int a[k1]; }
namespace n123 { int a[(int)1.0]; }
namespace n124 { int a[true]; }
namespace n125 { int a[u1]; }
namespace n128 { int a[(E)1]; }
namespace n129 { int a[CI{}]; }
namespace n130 { int a[CB{}]; }
namespace n143 { int *p = new int[2]; }
namespace n145 { int *p = new int[CI{}]; }
namespace n149 { int *p = new int[u1]; }
namespace n155 { template <class T> struct Q { int a[(T)1]; }; Q<int> q; }
namespace n161 { void f(char i) { switch (i) { case 300:; } } }
namespace n163 { void f(unsigned char i) { switch (i) { case 256:; } } }
namespace n164 { void f(long i) { switch (i) { case 3000000000:; } } }
namespace n165 { void f(bool i) { switch (i) { case 2:; } } }
namespace n166 { void f(bool i) { switch (i) { case 1:; } } }
namespace n167 { void f(E i) { switch (i) { case 1:; } } }
namespace n168 { void f(E i) { switch (i) { case 2:; } } }
namespace n169 { void f(U i) { switch (i) { case 1:; } } }
namespace n172 { void f(S i) { switch (i) { case S::s1:; } } }
namespace n174 { void f(int i) { switch (i) { case CI{}:; } } }
namespace n176 { void f(int i) { switch (i) { case AM{}:; } } }
namespace n177 { void f(int i) { switch (i) { case true:; } } }
namespace n178 { void f(int i) { switch (i) { case 1 ... 2:; } } }
namespace n181 { struct Q { int a : true; }; }
namespace n188 { struct Q { int a : u1; }; }
namespace n191 { static_assert(1); }
namespace n192 { static_assert(2); }
namespace n193 { static_assert(1.0); }
namespace n194 { static_assert(0.5); }
namespace n195 { static_assert(&gv); }
namespace n196 { static_assert("a"); }
namespace n199 { static_assert(CI{}); }
namespace n200 { static_assert(C2{}); }
namespace n201 { static_assert(CD{}); }
namespace n202 { static_assert(CX{}); }
namespace n204 { static_assert(u1); }
namespace n206 { static_assert(np == nullptr); }
namespace n207 { void f() { if constexpr (2) ; } }
namespace n208 { void f() { if constexpr (1.0) ; } }
namespace n209 { void f() { if constexpr (&gv) ; } }
namespace n211 { void f() { if constexpr (CX{}) ; } }
namespace n212 { void f() { if constexpr (nullptr) ; } }
namespace n213 { void f() noexcept(1); }
namespace n220 { void f() noexcept(u1); }
namespace n222 { void f() noexcept(CI{}); }
namespace n223 { void f() noexcept(CB{}); }
namespace n224 { void f() noexcept(CX{}); }
namespace n227 { void f() noexcept((bool)2); }
namespace n228 { template <int n> void f() noexcept(n); static_assert(noexcept(f<1>())); }
namespace n230 { struct Q { explicit(1) Q(int); }; }
namespace n234 { struct Q { explicit(CI{}) Q(int); }; }
namespace n235 { struct Q { explicit(CX{}) Q(int); }; }
namespace n240 { struct Q { explicit(u1) Q(int); }; }
namespace n241 { template <int n> struct Q { explicit(n) Q(int); }; Q<1> q(1); }
namespace n243 { enum A : bool { h = CB{} }; }
namespace n244 { enum A : bool { h = CI{} }; }
namespace n249 { enum A : int { h = CI{} }; }
namespace n250 { enum A : char { h = C2{} }; }
namespace n251 { enum A { h = CI{} }; }
namespace n255 { enum A { h = CB{} }; }
namespace n256 { enum class A { h = CI{} }; }
namespace n257 { enum class A { h = CB{} }; }
namespace n258 { enum A : bool { h = u1 }; }
namespace n267 { enum A : bool { h = CI{}, i = h }; }
namespace n272 { alignas(true) char al; }
// (explicit specializations whose arguments aren't constants: an empty pack, types, a template)
namespace n301 { template <class... T> struct M { }; template <> struct M<> { }; template <> struct M<int, char> { }; }
namespace n302 { template <class> struct B { }; template <template <class> class T> struct M { }; template <> struct M<B> { }; }
namespace n303 { template <int... N> struct M { }; template <> struct M<> { }; template <> struct M<1, 2> { }; }
namespace n305 { template <int... N> int f305() { return 1; } template <> int f305<1, 2>() { return 2; } }
namespace n306 { template <class T, int... N> int f306(T) { return 1; } template <> int f306<int, 1, 2>(int) { return 2; } }
namespace n307 { template <class T, int N> struct M307 { }; template <class T> struct M307<T, 2> { }; template <> struct M307<int, 3> { }; }
namespace n308 { template <int N> struct M308 { }; template class M308<2>; }
