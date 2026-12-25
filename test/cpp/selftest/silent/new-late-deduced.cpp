extern "C" int printf(const char *, ...);
using sz = decltype(sizeof 0); struct P { char b[64]; }; P pool; void *operator new(sz, P *, long) { printf("L"); return pool.b; }
template <class T> auto fa() { return new (&pool, 1) T; } template <class T> struct C { auto m() { return new (&pool, 1) T; } decltype(auto) s() { return *new (&pool, 1) T; } }; template <class T> constexpr int k(bool b) { return b ? 3 : (new (&pool, 1) T, 1); }
void before() { fa<int>(); C<int>().m(); C<int>().s(); static_assert(k<int>(true) == 3); k<int>(false); }
void *operator new(sz, P *, int) { printf("I"); return pool.b; }
int main() { before(); printf("\n"); }
