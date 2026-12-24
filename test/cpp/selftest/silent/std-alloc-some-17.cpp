// c-names-1224: a program that declares some of the usual global allocation and deallocation functions hides none of the implicit ones: a new
// and a delete call the form their type asks for, never the nearest declared one. The implicit ones are defined here by their symbols. g++
// 15.2's run at -std=c++17, which clang++ 23's equals.
extern "C" int printf(const char *, ...); extern "C" void *malloc(__SIZE_TYPE__); extern "C" void free(void *);
namespace std { enum class align_val_t : __SIZE_TYPE__ {}; }
void *operator new(__SIZE_TYPE__ n) { printf("own new %d\n", (int)n); return malloc(n); }
void *operator new[](__SIZE_TYPE__ n) { return malloc(n); }
void *operator new[](__SIZE_TYPE__ n, std::align_val_t) { return malloc(n); }
void operator delete(void *p, std::align_val_t) noexcept { printf("own aligned\n"); free(p); }
void operator delete(void *p, __SIZE_TYPE__, std::align_val_t) noexcept { printf("own sized aligned\n"); free(p); }
void operator delete[](void *p, __SIZE_TYPE__ n) noexcept { printf("own [] sized %d\n", (int)n); free(p); }
extern "C" void *_ZnwmSt11align_val_t(__SIZE_TYPE__ n, __SIZE_TYPE__ a) { printf("new aligned %d %d\n", (int)n, (int)a); return malloc(n); }
extern "C" void _ZdlPv(void *p) { printf("plain\n"); free(p); }
extern "C" void _ZdlPvm(void *p, __SIZE_TYPE__ n) { printf("sized %d\n", (int)n); free(p); }
extern "C" void _ZdaPv(void *p) { printf("[] plain\n"); free(p); }
extern "C" void _ZdaPvSt11align_val_t(void *p, __SIZE_TYPE__ a) { printf("[] aligned %d\n", (int)a); free(p); }
extern "C" void _ZdaPvmSt11align_val_t(void *p, __SIZE_TYPE__ n, __SIZE_TYPE__ a) { printf("[] sized aligned %d %d\n", (int)n, (int)a); free(p); }
struct alignas(32) A { char c[32]; };
struct D { int a; ~D() { a = 1; } };
int main() { delete new int; delete new A; delete[] new int[3]; delete[] new A[2]; delete[] new D[2]; return 0; }
