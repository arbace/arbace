int main(void) { return _Generic('\200\0\0\0', int: 0, default: 1) + ('\200\0\0\0' != -2147483647 - 1) * 2; }
