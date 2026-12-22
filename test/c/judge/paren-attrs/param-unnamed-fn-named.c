int id(int (__attribute__((unused)) int a, int b));
int sg(int a, int b) { return a - b; }
int id(int (*f)(int, int)) { return f(1, 1); }
int main(void) { return id(sg); }
