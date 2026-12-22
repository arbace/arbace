#define B bool
#define SA static_assert
#define TL thread_local
#define AL alignas
#define AO alignof
#define CE constexpr
#define TO typeof
#define TU typeof_unqual
SA(1);
static TL int t = 3;
AL(16) int a;
CE int c = 4;
int main(void) { B b = 7; TO(b) d = 9; const int k = 1; TU(k) u = 2; u++; return (b != 1) + (d != 1) + (AO(a) != 16) * 2 + t + c + u - 10; }
