#define W L'\x80000001'
int main(void) { return (sizeof(W) != 4) + _Generic(L'\xffffffff', int: 0, default: 2) + (L'\xffffffff' != -1) * 4 + (L'\x80000000' != -2147483647 - 1) * 8 + _Generic(L'\x80000000', int: 0, default: 16) + (L'\x7fffffff' != 2147483647) * 32; }
