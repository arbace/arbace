// cpp-shared-ptr-1223: a class has no built-in assignment ([over.built]): where no operator= is viable the trait and the requirement are false.
// Every one of these was true: the operator's nil, "the built-in one then", had counted as an answer (is_assignable<unique_ptr<B> &, D *>).
extern "C" int printf(const char *, ...);
struct B { int b; }; struct D : B {};
template <class T, class A> concept as = requires { static_cast<T (*)()>(nullptr)() = static_cast<A (*)()>(nullptr)(); };
template <class T> struct u1 { explicit u1(T *); u1(u1 &&); u1 &operator=(u1 &&); };
template <class T> struct u2 { template <class X = T> explicit u2(T *); u2(u2 &&); u2 &operator=(u2 &&); };
template <class T> struct u3 { explicit u3(T *); u3(u3 &&); u3 &operator=(u3 &&); u3 &operator=(decltype(nullptr)); };
template <class T> struct u4 { explicit u4(T *); u4(u4 &&); u4 &operator=(u4 &&); u4(const u4 &) = delete; u4 &operator=(const u4 &) = delete; };
template <class T> struct u5 { explicit u5(T *); u5(u5 &&) = default; u5 &operator=(u5 &&) = default; T *p; };
template <class T> struct u6 { explicit u6(T *); u6(decltype(nullptr)); u6(u6 &&); u6 &operator=(u6 &&); };
template <class T> struct u7 { explicit u7(T *); u7(u7 &&); u7 &operator=(u7 &&); template <class E> u7(u7<E> &&); template <class E> u7 &operator=(u7<E> &&); };
#define R(U) (int)as<U<B> &, B *>, (int)as<U<B> &, D *>, (int)as<U<B> &, decltype(nullptr)>, (int)as<U<B> &, U<B>>, (int)as<U<B> &, U<D>>
struct p1 { explicit p1(B *) {} p1(p1 &&) {} p1 &operator=(p1 &&) { return *this; } };
struct p2 { explicit p2(int) {} p2(const p2 &) = default; p2 &operator=(const p2 &) = default; };
struct p3 { explicit p3(int) {} };
struct p4 { p4(const p4 &) = default; };
int main() {
  printf("%d%d%d%d%d %d%d%d%d%d %d%d%d%d%d\n", R(u1), R(u2), R(u3));
  printf("%d%d%d%d%d %d%d%d%d%d %d%d%d%d%d %d%d%d%d%d\n", R(u4), R(u5), R(u6), R(u7));
  printf("%d%d\n", (int)__is_assignable(u1<B> &, D *), (int)__is_assignable(u6<B> &, D *));
  printf("%d%d%d%d%d%d\n", (int)__is_assignable(p1 &, B *), (int)__is_assignable(p2 &, int), (int)__is_assignable(p3 &, int), (int)__is_assignable(p4 &, int), (int)__is_assignable(p4 &, p3), (int)__is_convertible(int, p2)); 
}
