// cpp-diff-3-1223, [temp.constr.atomic]/3 with [temp.constr.op]/3: an atomic constraint whose substitution fails is not satisfied,
// and in a disjunction the second operand then decides; both failing, the constraint is not satisfied
// { dg-do compile { target c++20 } }
template <class T> requires (T::v > 0) || (sizeof(T) == 4) char f1(T);
long f1(...);
static_assert(sizeof(f1(1)) == 1);
static_assert(sizeof(f1('a')) == sizeof(long));
template <class T> concept S = T::v > 0 || sizeof(T) == 4;
static_assert(S<int>);
static_assert(!S<char>);
static_assert(S<char>); // { dg-error "static assertion failed" }
template <class T> requires ((T::v > 0) || (sizeof(T) == 4)) && (sizeof(T) > 0) char f2(T);
long f2(...);
static_assert(sizeof(f2(1)) == 1);
static_assert(sizeof(f2('a')) == sizeof(long));
template <class T> requires (sizeof(T) == 4) || (T::v > 0) char f3(T);
long f3(...);
static_assert(sizeof(f3(1)) == 1 && sizeof(f3('a')) == sizeof(long));
struct V1 { static constexpr int v = 1; char c[8]; };
struct V0 { static constexpr int v = 0; char c[8]; };
static_assert(S<V1> && !S<V0> && sizeof(f1(V1())) == 1 && sizeof(f1(V0())) == sizeof(long));
template <class T> concept N = !S<T> || requires(T t) { t.none(); } || (T::w == 1);
static_assert(N<char> && !N<int> && !N<V1>);
template <class T> requires (T::v > 0) || requires(T t) { t.g(); } void only(T);
void use() {
  only(V1());
  only(1); // { dg-error "no matching function" }
  only(V0()); // { dg-error "no matching function" }
}
