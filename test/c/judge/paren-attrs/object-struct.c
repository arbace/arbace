struct s { int a; };
struct s (__attribute__((unused)) x);
int main(void) { return x.a; }
