int main(void) { return _Generic(int (__attribute__((unused)) *), int *: 0, default: 1); }
