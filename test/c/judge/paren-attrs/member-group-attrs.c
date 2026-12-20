struct s { struct { int a; } x __attribute__((unused)), __attribute__((unused)) y, z [[maybe_unused]]; };
int main(void) { struct s s = {0}; return s.x.a + s.y.a + s.z.a; }
