int main(void) { return _Generic((true), bool: 0, default: 1) + _Generic((nullptr), void *: 1, default: 0) + _Generic(((false)), bool: 0, default: 1); }
