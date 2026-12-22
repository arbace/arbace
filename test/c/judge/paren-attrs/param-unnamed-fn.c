int id(int (__attribute__((unused)) int));
int sg(int a) { return a; }
int id(int (*f)(int)) { return f(0); }
int main(void) { return id(sg); }
