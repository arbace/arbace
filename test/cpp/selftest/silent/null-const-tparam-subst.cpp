// cpp-null-const-1224: a template parameter's zero converted to a pointer in a requirement and in a deduction's substitution, as in
// ordinary code (targ-zero?): g++ 15.2 takes each, as the base did, and d2ec3d1eed had judged them ill-formed, printing `0 0 0010 2
// 0` without a word (main's review, the queue's b83403e8e1: x4 to x8)
extern "C" int printf(const char *, ...);
int f(int *) { return 1; }
template <int M> concept C4 = requires { f(M); };
template <int M> concept C5 = requires (int *p) { p = M; };
template <class T, int M> concept D6 = requires (T p) { p = M; };
template <class T, int M> concept E6 = requires (T p, bool c) { c ? p : M; };
template <class T, int M> concept F6 = requires (T p) { T(M); };
template <class T, int M> concept G6 = requires (T (*g)(T)) { g(M); };
template <class T, T M> auto t7(int) -> decltype(f(M)) { return 1; }
template <class T, T M> int t7(long) { return 2; }
template <class T, T M, class = void> struct A8 { static constexpr int v = 0; };
template <class T> void g8(T);
template <class T, T M> struct A8<T, M, decltype(g8<int *>(M))> { static constexpr int v = 1; };
int main() {
  printf("%d %d %d%d%d%d %d %d\n", (int)C4<0>, (int)C5<0>, (int)D6<int *, 0>, (int)E6<int *, 0>, (int)F6<int *, 0>, (int)G6<int *, 0>,
         t7<int, 0>(0), A8<int, 0>::v);
}
