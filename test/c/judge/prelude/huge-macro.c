#define HL __builtin_huge_vall()
#define TWO HL + HL
int main(void) { return (sizeof(HL) != 16) + _Generic(HL, long double: 0, default: 2) + _Generic(TWO, long double: 0, default: 4) + _Generic(__builtin_infl(), long double: 0, default: 8); }
