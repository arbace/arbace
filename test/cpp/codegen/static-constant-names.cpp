// cpp-loud-1224: constants that name a variable written only when used, a thread-local one that is no constant, a block's static ([basic.start.static]/2)
extern "C" int printf(const char *, ...);
inline int iv = 3; inline int &ir = iv; template <class T> struct S { static T val; static T *q; static T &r; inline static T w = 32; inline static T &wr = w; };
template <class T> T S<T>::val = 31; template <class T> T *S<T>::q = &val; template <class T> T &S<T>::r = S<T>::val; template <class T> T vv = 6; template <class T> T &vr = vv<T>;
extern thread_local int tv; int &gt = tv; int *gp = &tv; thread_local int &tr = tv; thread_local int tv = 71; int e = gt;
int f() { static int l = 6; static int a[3] = {1, 2, 3}; static constinit int *q = &l; static constinit int *r = a + 1; static int &s = a[2]; static struct { int *p; int k; } t = {&a[1], 4}; l++; a[1]++; return *q * 1000 + *r * 100 + s * 10 + *t.p; }
template <class T> T tf(T x) { return x + 1; } auto &lr = tf<short>;
int main() { printf("%d %d %d %d %d\n", ir, *S<int>::q, S<int>::r, S<int>::wr, vr<int>); tv = 5; printf("%d %d %d %d %d %d\n", gt, *gp, tr, e, f(), lr(1)); }
