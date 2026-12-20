int id(int (__attribute__((unused))));
int sg(void) { return 0; }
int id(int (*f)(void)) { return f(); }
int main(void) { return id(sg); }
