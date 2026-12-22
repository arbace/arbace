struct s { __attribute__((unused)) struct { int a; } x, y; };
int main(void) { struct s s = {0}; return s.x.a + s.y.a; }
