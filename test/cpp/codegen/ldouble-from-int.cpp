// an integer converted to long double, folded to the x87 constant itself: its 64-bit significand holds every 64-bit integer,
// which the evaluator's double does not (2^53 + 1, 2^64 - 1, a negative one)
#include <cstdio>
constexpr long double ld = 9007199254740993LL, um = 18446744073709551615ULL, neg = -9007199254740993LL;
int main() { std::printf("%.20Lg %.20Lg %.20Lg\n", ld, um, neg); }
