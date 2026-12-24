// options-silent-1224: which global allocation functions a new or a delete calls is the standard's: the sized deallocation functions
// are usual ones from C++14 (N3778), the aligned forms from C++17 (P0035R4). Every standard had called both, in silence. g++ 15.2's
// runs at -std=c++11, which clang++ 23's equal.
extern "C" int printf(const char *, ...); extern "C" void *malloc(__SIZE_TYPE__); extern "C" void free(void *);
#if __cplusplus > 201402L
namespace std { enum class align_val_t : __SIZE_TYPE__ {}; }
#else
namespace std { enum class align_val_t : __SIZE_TYPE__; }
#endif
void *operator new(__SIZE_TYPE__ n) { printf("new\n"); return malloc(n); }
void *operator new(__SIZE_TYPE__ n, std::align_val_t a) { printf("new aligned %d\n", (int)a); return malloc(n); }
void operator delete(void *p) noexcept { printf("delete\n"); free(p); }
void operator delete(void *p, __SIZE_TYPE__) noexcept { printf("delete sized\n"); free(p); }
void operator delete(void *p, std::align_val_t) noexcept { printf("delete aligned\n"); free(p); }
void operator delete(void *p, __SIZE_TYPE__, std::align_val_t) noexcept { printf("delete sized aligned\n"); free(p); }
struct alignas(32) A { char c[32]; };
struct C { int a; void operator delete(void *p, __SIZE_TYPE__ n) { printf("class %d\n", (int)n); free(p); } };
int main() { int *p = new int(3); delete p; A *a = new A; delete a; delete new C; return 0; }
