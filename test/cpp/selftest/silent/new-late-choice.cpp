// cpp-vector-order-1225: the allocation function a template's instance names: the unit's end for a function's, the point of instantiation for a class's
extern "C" int printf(const char *, ...);
struct P { char b[64]; }; P pool;
template <class T> T &&dv() noexcept;
void *operator new(decltype(sizeof 0), P *, long) noexcept { return pool.b; }
template <class T> int dep() { return (int)(noexcept(new (&pool, 1) T)); }
template <class T> int ndep() { return (int)(noexcept(new (&pool, 1) int)); }
template <class T> struct K { static constexpr int v = noexcept(new (&pool, 1) T); int m() { return noexcept(new (&pool, 1) T); } };
template <class T> int early() { return noexcept(new (&pool, 1) T); }
template <class T> struct K0 { static constexpr int v = noexcept(new (&pool, 1) T); };
int e0 = early<int>() * 10 + K0<int>::v;
int plain() { return noexcept(new (&pool, 1) int); }
void *operator new(decltype(sizeof 0), P *, int) { return pool.b; }
int main() { printf("%d%d %d%d %d %d %d%d\n", dep<int>(), ndep<int>(), K<int>::v, K<int>().m(), e0, plain(), early<int>(), K0<int>::v); }
