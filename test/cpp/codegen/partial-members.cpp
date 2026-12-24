// cpp-diff-3-1223: a partial specialization's members defined outside it, its arguments written with a macro as vector.tcc writes
// hash<_GLIBCXX_STD_C::vector<bool, _Alloc>>'s, are its own: the primary has no operator() ([temp.spec.partial.member]).
extern "C" int printf(const char *, ...);
#define DET(n, ...) template <class T, class = void> struct n { static constexpr int value = 0; }; template <class T> struct n<T, \
  V<decltype(__VA_ARGS__)>> { static constexpr int value = 1; };
template <class...> using V = void; template <class T> T &&dv();
namespace N1 {
template <class T> struct Al { T *p; void dealloc(T *) {} }; template <class T, class U> struct Rep;
template <template <class, class...> class X, class T, class... Us, class U> struct Rep<X<T, Us...>, U> { typedef X<U, Us...> type;
};
template <class A> struct Tr { template <class U> using rebind = typename Rep<A, U>::type;
static void dealloc(A &a, typename A::vt *p) { a.dealloc(p); } };
template <class T> struct Tr<Al<T>> { template <class U> using rebind = Al<U>; static void dealloc(Al<T> &a, T *p) { a.dealloc(p);
} };
template <class T, class A = Al<T>> struct Ve { typedef T vt; A a; T *d; Ve() : d(nullptr) {} ~Ve() { Tr<A>::dealloc(a, d); }
void push(T) {} };
template <class A> struct Ve<bool, A> { typedef typename Tr<A>::template rebind<unsigned long> BA; BA a; unsigned long *d;
Ve() : d(nullptr) {} ~Ve() { Tr<BA>::dealloc(a, d); } int size() const { return 1; } };
#define NSM N1::
template <class T, bool = __is_enum(T)> struct HB { private: HB(HB &&); ~HB(); };
template <class T> struct HB<T, true> { unsigned long operator()(T) const { return 1; } }; template <class T> struct H : HB<T> {};
template <class A> struct H<NSM Ve<bool, A>> { unsigned long operator()(const Ve<bool, A> &v) const noexcept; };
template <class A> unsigned long H<NSM Ve<bool, A>>::operator()(const Ve<bool, A> &v) const noexcept { return v.size(); }
}
using namespace N1;
DET(hash_, H<T>()(dv<const T &>()))
template <class T, class U> struct Q { int a() { return 1; } }; template <class T> struct Q<T, int> { int a(); int b(T);
static int c; }; template <class T> int Q<T, int>::a() { return 2; } template <class T> int Q<T, int>::b(T) { return 3; }
template <class T> int Q<T, int>::c = 4; template <class T> struct Q<T *, char> { int b(T); };
template <class T> int Q<T *, char>::b(T) { return 5; }
DET(hasb, dv<T &>().b(1)) DET(hasc, T::c)
int main() {
  printf("%d%d%d%d%d%d\n", hasb<Q<int, int>>::value, hasb<Q<int, long>>::value, hasb<Q<int *, char>>::value, hasb<Q<int,
      char>>::value, hasc<Q<int, int>>::value, hasc<Q<int, char>>::value); printf("%d%d%d%d\n", Q<int, int>().a(), Q<int,
      char>().a(), Q<int, int>().b(1), Q<int *, char>().b(1)); printf("%d\n", (int)H<Ve<bool>>()(Ve<bool>())); printf("%d%d\n",
      hash_<Ve<int>>::value, hash_<Ve<bool>>::value); Ve<int> v; v.push(3); printf("%d %d\n", v.d == nullptr,
      (int)sizeof(H<Ve<int>>)); }
