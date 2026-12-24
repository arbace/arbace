// cpp-words-2-1224 (ab0c's third reading): an ordinary object -- not constexpr -- of a constexpr constructor that news: its
// allocation runs, a replaced operator new counting it (2599351717 had folded it away, 0 for 1); values by hand, as main reports
// g++'s and clang++'s count
extern "C" int printf(const char *, ...); extern "C" void *malloc(__SIZE_TYPE__); extern "C" void free(void *);
int news = 0;
void *operator new(__SIZE_TYPE__ n) { news++; return malloc(n); }
void operator delete(void *p) noexcept { free(p); }
void operator delete(void *p, __SIZE_TYPE__) noexcept { free(p); }
struct K { int v; constexpr K(int k) : v(k) { new int(k); } };
int main() { K k(4); printf("%d %d\n", news, k.v); }
