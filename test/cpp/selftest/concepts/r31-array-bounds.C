// judged: all
struct Q { int a, b; };
extern int e[]; int e[] = {1, 2, 3}; static_assert(sizeof(e) == 12);
extern int f[4]; extern int f[]; static_assert(sizeof(f) == 16);
extern int g[]; static_assert(sizeof(g) == 12); // { dg-error "incomplete" }
int g[] = {1, 2, 3}; static_assert(sizeof(g) == 12);
extern int h[]; int hs() { return sizeof(h); } // { dg-error "incomplete" }
int h[] = {1, 2}; int ht() { return sizeof(h); } static_assert(sizeof(h) == 8);
template <class T> struct A { static int a[]; }; template <class T> int A<T>::a[] = {1, 2, 3};
template <> int A<long>::a[] = {1, 2, 3, 4, 5}; static_assert(sizeof(A<int>::a) == 12 && sizeof(A<long>::a) == 20);
template <class T> struct A<T *> { static int a[]; }; template <class T> int A<T *>::a[] = {4, 5}; static_assert(sizeof(A<int *>::a) == 8);
template <int... N> struct K { static int a[]; }; template <int... N> int K<N...>::a[] = {N..., 0};
static_assert(sizeof(K<>::a) == 4 && sizeof(K<4, 5>::a) == 12);
template <int... N> int pv[] = {N..., 7, 7}; static_assert(sizeof(pv<>) == 8 && sizeof(pv<1, 2>) == 16);
template <class T> struct M { static int a[][2]; }; template <class T> int M<T>::a[][2] = {{1, 2}, {3, 4}, {5}}; static_assert(sizeof(M<int>::a) == 24);
int m3[][2] = {1, 2, 3, 4, 5}; static_assert(sizeof(m3) == 24);
Q qs[] = {Q{1, 2}, 3, 4, {5}}; static_assert(sizeof(qs) == 24);
template <class T> extern int ev[]; template <class T> int ev[] = {1, 2, 3}; static_assert(sizeof(ev<int>) == 12);
