// std: gnu++20
// queue 872: a specifier from a macro that is not the first
#define INLINE inline
extern INLINE int f() { return 0; }
namespace n { extern INLINE int v = 0; }
int main() { return f() + n::v; }
