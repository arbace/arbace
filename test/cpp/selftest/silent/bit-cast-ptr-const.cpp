// cpp-ordinary-cures-1225: [bit.cast]/3, a bit_cast of a pointer is no constant expression: refused
int g;
constexpr unsigned long x = __builtin_bit_cast(unsigned long, &g);
int main() { return x == 0; }
