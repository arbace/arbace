// cpp-friends-2-1224: a requirement naming a private member holds only for what a friend declaration names ([class.friend],
// [temp.over.link]/6, [basic.lookup.elab], [namespace.memdef]/3): the template-head compared, a `friend F;` of a type that is no
// class befriending nothing, an elaborated friend name found in the enclosing class or its base as declared so far. g++ 15.2 and
// clang++ 23 refuse each line marked below (the silent rows friend-y-*, their programs). O2 comes before ::F, whose later
// declaration would change the meaning of the F its friend names otherwise ([basic.scope.class], g++'s changes-meaning).
// judged: all
#define G template<class T> static constexpr bool g() { return requires (T t) { t.p; }; }
class C1;
template<class T> constexpr bool f(int);
template<int N, class U = C1> constexpr bool f(int);
class C1 { int p = 1; template<class T> friend constexpr bool f(int); };
template<class T> constexpr bool f(int) { return requires (T t) { t.p; }; }
template<int N, class U> constexpr bool f(int) { return requires (U u) { u.p; }; }
struct O2 { class C { int p = 1; friend class F; }; class F { public: G }; };
struct F { G };
template<class F> class C2 { int p = 1; friend F; };
namespace n { typedef int F; class D { int p = 1; friend F; }; }
struct O1 { class F; class C { int p = 1; friend class F; }; class F { public: G }; };
struct B { class F; };
struct O3 : B { class C { int p = 1; friend class F; }; };
class B::F { public: G };
int main() {
  static_assert(f<C1>(0), "");
  static_assert(f<1>(0), "");             // { dg-error "failed" }
  static_assert(F::g<C2<int>>(), "");     // { dg-error "failed" }
  static_assert(F::g<C2<F>>(), "");
  static_assert(F::g<n::D>(), "");        // { dg-error "failed" }
  static_assert(O1::F::g<O1::C>(), "");
  static_assert(F::g<O1::C>(), "");       // { dg-error "failed" }
  static_assert(O2::F::g<O2::C>(), "");   // { dg-error "failed" }
  static_assert(F::g<O2::C>(), "");
  static_assert(B::F::g<O3::C>(), "");
  static_assert(F::g<O3::C>(), "");       // { dg-error "failed" }
}
