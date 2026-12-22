// std: gnu++20
// queue 872: a specifier from a macro that is not the first
// text: {:empty 1}
#define CONSTEXPR constexpr
static CONSTEXPR int f() { return 0; }
static CONSTEXPR int n = 3;
int a[n];
int main() { static_assert(f() == 0); return f() + sizeof(a) / sizeof(int) - 3; }
