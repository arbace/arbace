struct s { char a; long b; int c[3]; };
#define O(m) __builtin_offsetof(struct s, m); int z = 0
int main(void) { unsigned long x = O(c[1]); return _Generic(__builtin_offsetof(struct s, b), unsigned long: 0, default: 1) + x - 20 + z; }
