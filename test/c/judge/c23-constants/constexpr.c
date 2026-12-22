#define T true
#define N nullptr
constexpr auto k = T;
constexpr typeof(N) n = N;
constexpr int *q = N;
int main(void) { return _Generic(k, bool: 0, default: 1) + (q != n); }
