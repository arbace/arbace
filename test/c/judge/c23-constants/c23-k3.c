#define N nullptr
#define T true
int main(void) { auto f = N; auto g = T; return (_Generic(f, void *: 1, default: 2) == 2 ? 0 : 1) + (sizeof(g) == 1 ? 0 : 2); }
