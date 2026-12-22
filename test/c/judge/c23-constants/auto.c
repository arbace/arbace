#define T true
#define N nullptr
int main(void) { auto a = T; auto b = N; auto c = (T); a = 4; c = 9; return (a != 1) + (c != 1) * 2 + _Generic(b, void *: 4, default: 0); }
