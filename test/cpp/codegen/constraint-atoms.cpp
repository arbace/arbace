// Each atomic constraint is satisfied or not on its own ([temp.constr.atomic]/3): a decltype that fails in its substitution makes
// that atom not satisfied -- decltype-of's stand-in type had made `!same<Foo<T>, long>` true for a T without foo, a candidate and
// a partial specialization guarded by it kept -- and a disjunction's first operand whose substitution fails is not satisfied,
// the second then deciding ([temp.constr.op]/4); a80665d's probes of 31a52c1ca7 (cpp-iter-concepts-1223)
extern "C" int printf(const char *, ...);
template <class T> T &&dv();
template <class A, class B> constexpr bool same = false;
template <class A> constexpr bool same<A, A> = true;
template <class T> using Foo = decltype(dv<T &>().foo());
template <bool B, class T = void> struct enable_if {};
template <class T> struct enable_if<true, T> { using type = T; };
struct X {}; struct Y { int foo() { return 0; } };
template <class T> concept NL = !same<Foo<T>, long>;
template <class T> char r1(T, typename enable_if<NL<T>, int>::type = 0) { return 0; } long r1(...) { return 0; }
template <class T> typename enable_if<NL<T>, char>::type r2(T) { return 0; } long r2(...) { return 0; }
template <class T> using E = typename enable_if<NL<T>, char>::type;
template <class T> E<T> r6(T) { return 0; } long r6(...) { return 0; }
template <class T, class = void> struct P { static constexpr int v = 8; };
template <class T> struct P<T, typename enable_if<NL<T>>::type> { static constexpr int v = 1; };
template <class T> requires (T::v > 0) || (sizeof(T) == 4) char f1(T) { return 0; } long f1(...) { return 0; }
template <class T> concept S = T::v > 0 || sizeof(T) == 4;
template <class T> requires ((T::v > 0) || (sizeof(T) == 4)) && (sizeof(T) > 0) char f2(T) { return 0; } long f2(...) { return 0; }
int main() {
  printf("NL %d %d\n", (int)NL<X>, (int)NL<Y>);
  printf("r1 %d %d r2 %d %d r6 %d %d\n", (int)sizeof(r1(X())), (int)sizeof(r1(Y())), (int)sizeof(r2(X())), (int)sizeof(r2(Y())),
         (int)sizeof(r6(X())), (int)sizeof(r6(Y())));
  printf("P %d %d\n", P<X>::v, P<Y>::v);
  printf("f1 %d S %d %d f2 %d\n", (int)sizeof(f1(1)), (int)S<int>, (int)S<char>, (int)sizeof(f2(1)));
  return 0;
}
