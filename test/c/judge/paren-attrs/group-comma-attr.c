struct s { int a; } x, __attribute__((unused)) y;
int main(void) { return x.a + y.a; }
