// { dg-do compile { target c++20 } }
// std: gnu++23
// cpp-narrow-targs-1224: no converted constant expression of the type its place asks ([expr.const]/12), refused by g++ 15.2 and clang++ 23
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
namespace n000 { Z<2> z; } // { dg-error "" }
namespace n001 { Z<1.0> z; } // { dg-error "" }
namespace n004 { Z<-1> z; } // { dg-error "" }
namespace n005 { Z<k2> z; } // { dg-error "" }
namespace n007 { Z<d> z; } // { dg-error "" }
namespace n008 { Z<nullptr> z; } // { dg-error "" }
namespace n009 { Z<np> z; } // { dg-error "" }
namespace n010 { Z<&gv> z; } // { dg-error "" }
namespace n012 { Z<S::s1> z; } // { dg-error "" }
namespace n013 { Z<'a'> z; } // { dg-error "" }
namespace n016 { Z<sizeof(int)> z; } // { dg-error "" }
namespace n022 { Z<CD{}> z; } // { dg-error "" }
namespace n023 { Z<C2{}> z; } // { dg-error "" }
namespace n024 { Z<CX{}> z; } // { dg-error "" }
namespace n025 { Z<AM{}> z; } // { dg-error "" }
namespace n026 { Z<"a"> z; } // { dg-error "" }
namespace n028 { Z<k2 | 1> z; } // { dg-error "" }
namespace n029 { ZE<1> z; } // { dg-error "" }
namespace n031 { ZE<true> z; } // { dg-error "" }
namespace n032 { ZE<u1> z; } // { dg-error "" }
namespace n033 { ZE<0> z; } // { dg-error "" }
namespace n034 { ZU<1> z; } // { dg-error "" }
namespace n037 { ZU<S::s1> z; } // { dg-error "" }
namespace n038 { ZS<1> z; } // { dg-error "" }
namespace n040 { ZS<u1> z; } // { dg-error "" }
namespace n041 { ZS<k1> z; } // { dg-error "" }
namespace n042 { C<300> z; } // { dg-error "" }
namespace n045 { C<-129> z; } // { dg-error "" }
namespace n047 { C<200u> z; } // { dg-error "" }
namespace n048 { C<1.0> z; } // { dg-error "" }
namespace n051 { C<nullptr> z; } // { dg-error "" }
namespace n052 { N<-1> z; } // { dg-error "" }
namespace n054 { N<-1L> z; } // { dg-error "" }
namespace n055 { N<4294967296> z; } // { dg-error "" }
namespace n056 { N<1.5> z; } // { dg-error "" }
namespace n057 { N<nullptr> z; } // { dg-error "" }
namespace n058 { N<~0> z; } // { dg-error "" }
namespace n060 { UC<256> z; } // { dg-error "" }
namespace n062 { UC<k2 * 200> z; } // { dg-error "" }
namespace n063 { I<3000000000> z; } // { dg-error "" }
namespace n064 { I<3000000000u> z; } // { dg-error "" }
namespace n066 { I<1.0f> z; } // { dg-error "" }
namespace n067 { I<d> z; } // { dg-error "" }
namespace n069 { I<CD{}> z; } // { dg-error "" }
namespace n070 { I<nullptr> z; } // { dg-error "" }
namespace n071 { I<&gv> z; } // { dg-error "" }
namespace n072 { I<S::s1> z; } // { dg-error "" }
namespace n076 { L<~0ul> z; } // { dg-error "" }
namespace n077 { UL<-1> z; } // { dg-error "" }
namespace n079 { L<1.0> z; } // { dg-error "" }
namespace n081 { IP<0> z; } // { dg-error "" }
namespace n085 { ZE<(E)2.5> z; } // { dg-error "" }
namespace n087 { C<(char)300.0> z; } // { dg-error "" }
namespace n088 { I<(int)1e20> z; } // { dg-error "" }
namespace n089 { template <bool b = 2> struct Q {}; Q<> q; } // { dg-error "" }
namespace n091 { template <char c = 300> struct Q {}; Q<> q; } // { dg-error "" }
namespace n092 { template <E e = 1> struct Q {}; Q<> q; } // { dg-error "" }
namespace n093 { template <class T, T t> struct Q {}; Q<bool, 2> q; } // { dg-error "" }
namespace n095 { template <class T, T t> struct Q {}; Q<E, 1> q; } // { dg-error "" }
namespace n096 { template <class T, T t> struct Q {}; Q<char, 300> q; } // { dg-error "" }
namespace n099 { template <bool... b> struct Q {}; Q<1, 2> q; } // { dg-error "" }
namespace n102 { template <int n> struct R { C<n> z; }; R<300> r; } // { dg-error "" }
namespace n105 { template <bool b> void f() {} void g() { f<2>(); } } // { dg-error "" }
namespace n113 { template <bool b> constexpr int v113 = 1; int x113 = v113<2>; } // { dg-error "" }
namespace n115 { template <bool b> using Al = int; Al<2> x; } // { dg-error "" }
namespace n116 { template <bool b> struct P {}; template <> struct P<2> {}; } // { dg-error "" }
namespace n118 { template <bool b> struct P {}; template struct P<2>; } // { dg-error "" }
namespace n119 { int a[1.0]; } // { dg-error "" }
namespace n120 { int a[2.0 + 1]; } // { dg-error "" }
namespace n122 { int a[d]; } // { dg-error "" }
namespace n126 { int a[S::s1]; } // { dg-error "" }
namespace n127 { int a[-1]; } // { dg-error "" }
namespace n131 { int a[CD{}]; } // { dg-error "" }
namespace n132 { int a[AM{}]; } // { dg-error "" }
namespace n133 { int a[CX{}]; } // { dg-error "" }
namespace n134 { int a[nullptr]; } // { dg-error "" }
namespace n135 { int a[&gv]; } // { dg-error "" }
namespace n136 { int a[1][2.0]; } // { dg-error "" }
namespace n137 { struct Q { int a[1.0]; }; } // { dg-error "" }
namespace n138 { void f138() { int a138[2.0]; } } // { dg-error "" }
namespace n139 { void f(int a[2.0]); } // { dg-error "" }
namespace n140 { typedef int T140[2.0]; } // { dg-error "" }
namespace n141 { int s = sizeof(int[2.0]); } // { dg-error "" }
namespace n146 { int *p = new int[AM{}]; } // { dg-error "" }
namespace n150 { int *p = new int[nullptr]; } // { dg-error "" }
namespace n151 { int *p = new int[CX{}]; } // { dg-error "" }
namespace n152 { int *p = new int[2][3.0]; } // { dg-error "" }
namespace n154 { double e = 2; int *p = new int[2][(int)e]; } // { dg-error "" }
namespace n156 { template <class T> struct Q156 { int a156[(T)1]; }; Q156<double> q156; } // { dg-error "" }
namespace n157 { template <class T> struct Q157 { int a157[T{} + 1]; }; Q157<double> q157; } // { dg-error "" }
namespace n158 { void f(int i) { switch (i) { case 1.0:; } } } // { dg-error "" }
namespace n159 { void f(int i) { switch (i) { case d:; } } } // { dg-error "" }
namespace n160 { void f(int i) { switch (i) { case 3000000000:; } } } // { dg-error "" }
namespace n162 { void f(unsigned i) { switch (i) { case -1:; } } } // { dg-error "" }
namespace n170 { void f(U i) { switch (i) { case S::s1:; } } } // { dg-error "" }
namespace n171 { void f(S i) { switch (i) { case 1:; } } } // { dg-error "" }
namespace n173 { void f(int i) { switch (i) { case nullptr:; } } } // { dg-error "" }
namespace n175 { void f(int i) { switch (i) { case CD{}:; } } } // { dg-error "" }
namespace n179 { struct Q { int a : 2.0; }; } // { dg-error "" }
namespace n180 { struct Q { int a : d; }; } // { dg-error "" }
namespace n183 { struct Q { int a : CD{}; }; } // { dg-error "" }
namespace n185 { struct Q { int a : AM{}; }; } // { dg-error "" }
namespace n186 { struct Q { int a : CX{}; }; } // { dg-error "" }
namespace n187 { struct Q { int a : S::s1; }; } // { dg-error "" }
namespace n189 { struct Q { int a : nullptr; }; } // { dg-error "" }
namespace n190 { struct Q190 { int a190 : -1; }; } // { dg-error "" }
namespace n197 { static_assert(nullptr); } // { dg-error "" }
namespace n203 { static_assert(AM{}); } // { dg-error "" }
namespace n205 { static_assert(S::s1); } // { dg-error "" }
namespace n210 { void f() { if constexpr (S::s1) ; } } // { dg-error "" }
namespace n214 { void f() noexcept(2); } // { dg-error "" }
namespace n215 { void f() noexcept(1.0); } // { dg-error "" }
namespace n216 { void f() noexcept(d); } // { dg-error "" }
namespace n217 { void f() noexcept(k2); } // { dg-error "" }
namespace n218 { void f() noexcept(&gv); } // { dg-error "" }
namespace n221 { void f() noexcept(S::s1); } // { dg-error "" }
namespace n225 { void f() noexcept(C2{}); } // { dg-error "" }
namespace n226 { void f() noexcept(CD{}); } // { dg-error "" }
namespace n229 { template <int n> void f() noexcept(n) {} void g() { f<2>(); } } // { dg-error "" }
namespace n231 { struct Q { explicit(2) Q(int); }; } // { dg-error "" }
namespace n232 { struct Q { explicit(1.0) Q(int); }; } // { dg-error "" }
namespace n233 { struct Q { explicit(k2) Q(int); }; } // { dg-error "" }
namespace n236 { struct Q { explicit(C2{}) Q(int); }; } // { dg-error "" }
namespace n237 { struct Q { explicit(&gv) Q(int); }; } // { dg-error "" }
namespace n239 { struct Q { explicit(S::s1) Q(int); }; } // { dg-error "" }
namespace n242 { template <int n> struct Q { explicit(n) Q(int); }; Q<2> q(1); } // { dg-error "" }
namespace n245 { enum A : bool { h = CD{} }; } // { dg-error "" }
namespace n246 { enum A : bool { h = C2{} }; } // { dg-error "" }
namespace n247 { enum A : bool { h = CX{} }; } // { dg-error "" }
namespace n248 { enum A : bool { h = AM{} }; } // { dg-error "" }
namespace n252 { enum A { h = CD{} }; } // { dg-error "" }
namespace n253 { enum A { h = AM{} }; } // { dg-error "" }
namespace n254 { enum A { h = CX{} }; } // { dg-error "" }
namespace n261 { enum A : bool { h = np }; } // { dg-error "" }
namespace n262 { enum A : bool { h = 2.5 }; } // { dg-error "" }
namespace n263 { enum A { h = 1.0 }; } // { dg-error "" }
namespace n264 { enum A { h = nullptr }; } // { dg-error "" }
namespace n265 { enum A { h = &gv }; } // { dg-error "" }
namespace n266 { enum A { h = S::s1 }; } // { dg-error "" }
namespace n268 { alignas(8.0) int al; } // { dg-error "" }
namespace n270 { alignas(S::s1) char al; } // { dg-error "" }
namespace n271 { alignas(nullptr) char al; } // { dg-error "" }
namespace n311 { template <int... N> struct M311 { }; template <> struct M311<1, 2.5> { }; } // { dg-error "" }
namespace n312 { template <int N> struct M312 { }; template <> struct M312<2.5> { }; } // { dg-error "" }
namespace n313 { template <bool... N> struct M313 { }; template <> struct M313<1, 2> { }; } // { dg-error "" }
namespace n314 { template <int... N> struct M314 { }; template struct M314<1, 2.5>; } // { dg-error "" }
namespace n315 { template <class T, int... N> struct M315 { }; template <class T> struct M315<T, 1, 2.5> { }; } // { dg-error "" }
namespace n316 { template <class T, int N> struct M316 { }; template <class T> struct M316<T, 2.5> { }; } // { dg-error "" }
namespace n317 { template <int... N> void f317(); template <> void f317<1, 2.5>() { } } // { dg-error "" }
namespace n318 { template <int N> void f318(); template <> void f318<2.5>() { } } // { dg-error "" }
namespace n319 { template <int... N> int v319 = 1; template <> int v319<1, 2.5> = 2; } // { dg-error "" }
namespace n320 { struct Q320 { template <int N> struct M320 { }; template <> struct M320<2.5> { }; }; } // { dg-error "" }
namespace n321 { template <int N> struct M321 { }; struct Q321 : M321<2.5> { }; } // { dg-error "" }
