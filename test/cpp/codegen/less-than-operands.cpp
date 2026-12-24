// cpp-loud-1224: in a template argument the < after a member of an object, a character, a subscript, true or a cast name is the operator, [temp.names]/3
extern "C" int printf(const char *, ...);
#define P(...) printf("%d %d %d %d\n", __VA_ARGS__)
template <int N> struct il { static constexpr int v = N; }; struct S { int z; static const int k = 2; template <int M> constexpr int t() const { return M; } }; constexpr S so{3}; constexpr const S *sp = &so; constexpr int ar[] = {4, 5};
template <class T> int f(T x) { constexpr S l{1}; return il<l.z < 9>::v + il<(l.t<3>() > 2)>::v + il<so.t<4>()>::v; }
int main() { P(il<so.z < 9>::v, il<sp->z < 2>::v, il<(int)ar[0] < 3>::v, il<'x' < 9>::v); P(il<so.k < 9>::v, il<so.t<7>()>::v, il<sp->t<8>()>::v, f(1)); P(il<true < 2>::v, il<ar[1] < 6>::v, il<sizeof(int) < 5>::v, il<(volatile int)so.z < 3>::v); }
