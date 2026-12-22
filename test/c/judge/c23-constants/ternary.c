#define T true
#define N nullptr
int g;
int main(void) { int *p = T ? N : &g; return _Generic(T ? N : &g, int *: 0, default: 1) + (p != 0) + _Generic(T ? T : T, int: 0, default: 2); }
