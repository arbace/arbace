struct s { int (__attribute__((unused)) a) : 3; };
int main(void) { struct s s = {1}; return s.a - 1; }
