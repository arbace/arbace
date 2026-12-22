#define CT(a, b) __builtin_types_compatible_p(a, b); int z = 0
int main(void) { int x = CT(int, long); int y = __builtin_types_compatible_p(int[], int[5]); int w = __builtin_types_compatible_p(int (int), int (int)); int v = __builtin_types_compatible_p(int (*)(int), int (*)(long)); int u = __builtin_types_compatible_p(void, void); return x + !y + !w + v + !u + z; }
