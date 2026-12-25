// cpp-vector-order-1225: the same, called
extern "C" int printf(const char *, ...);
struct P { char b[64]; }; P pool;
void *operator new(decltype(sizeof 0), P *, long) { printf("long "); return pool.b; }
template <class T> void dep() { new (&pool, 1) T; }
template <class T> void ndep() { new (&pool, 1) int; }
template <class T> void early() { new (&pool, 1) T; }
void plain() { early<int>(); new (&pool, 1) int; }
void *operator new(decltype(sizeof 0), P *, int) { printf("int "); return pool.b; }
int main() { dep<int>(); ndep<int>(); early<int>(); plain(); auto l = [](auto x) { new (&pool, 1) decltype(x); }; l(1); printf("\n"); }
