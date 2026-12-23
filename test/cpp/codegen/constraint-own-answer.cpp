// A constraint's satisfaction is its own answer ([temp.constr.atomic]/3): a decltype that fails in a requires-clause asked on the
// way -- a signature's noexcept asking a trait, the trait an assignment, the assignment a constrained converting constructor --
// fails that clause alone, not the signature being substituted; and a constraint's && and || short-circuit, the second operand
// never substituted when the first decides ([temp.constr.op]/3-4). The code generator had dropped such a signature, which made
// std::swappable, movable and output_iterator false for <format>'s _Sink_iter (cpp-iter-concepts-1223)
extern "C" int printf(const char *, ...);
template <class T> T &&dv();
template <class A, class B> constexpr bool same = false;
template <class A> constexpr bool same<A, A> = true;
template <class T> using Beg = decltype(dv<T &>().begin());
template <class T> concept HasBeg = same<Beg<T>, char *>;
struct View { View() {} template <class R> requires (!same<R, View>) && same<Beg<R>, char *> View(R &&) {} };
struct SN { int i = 0; SN() {} SN(const SN &) = default; SN &operator=(const SN &) = default; SN &operator=(View) { return *this; } };
struct Str { char *begin() { return 0; } };
template <class T> constexpr bool nt() { return __is_nothrow_assignable(T &, T &&); }
// the signature's noexcept asks the trait: its inner failure is not the signature's
template <class T> auto sw(T &a, T &b) noexcept(nt<T>()) -> decltype(a = static_cast<T &&>(b), char()) { return 0; }
long sw(...);
// a failure in the signature's own immediate context still drops it: an alias whose decltype fails, as a template parameter's
// default and in a parameter's type
template <class T, class = Beg<T>> char nd(int) { return 0; } template <class T> long nd(...) { return 0; }
template <class T> char np(int, Beg<T> * = 0) { return 0; } template <class T> long np(...) { return 0; }
// the disjunction true by its first operand, the second never substituted
template <class T> requires (sizeof(T) == 4) || (T::v > 0) char o1(T) { return 0; }
long o1(...);
// the conjunction false by its first operand: the second, a hard error if substituted, never is
template <class T> constexpr bool boom() { static_assert(sizeof(T) == 1, "never instantiated"); return true; }
template <class T> requires (sizeof(T) == 1) && (boom<T>()) char o2(T) { return 0; }
long o2(...);
// the conjunction false by its first operand, its second never substituted: Bad<S> is first instantiated in main, where the
// argument-dependent lookup of g finds g(S), declared after o3's call (eager, Bad<S>::v had been 8 from g(...) at that call)
struct S { int a; };
long g(...);
template <class T> struct Bad { static constexpr int v = sizeof(g(T())); };
template <class T> requires (sizeof(T) == 1) && (Bad<T>::v > 0) char o3(T) { return 0; }
long o3(...);
constexpr int o3r = sizeof(o3(S()));
char g(S);
int main() {
  SN a, b; Str s, t;
  printf("sw %d %d\n", (int)sizeof(sw(a, b)), (int)sizeof(sw(s, t)));
  printf("nd %d %d np %d %d\n", (int)sizeof(nd<SN>(0)), (int)sizeof(nd<Str>(0)), (int)sizeof(np<SN>(0)), (int)sizeof(np<Str>(0)));
  printf("HasBeg %d %d\n", (int)HasBeg<SN>, (int)HasBeg<Str>);
  printf("o1 %d o2 %d o3 %d bad %d\n", (int)sizeof(o1(1)), (int)sizeof(o2(1)), o3r, Bad<S>::v);
  printf("nt %d %d\n", (int)nt<SN>(), (int)nt<Str>());
  return 0;
}
