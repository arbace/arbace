struct s { int p; struct { struct { int a, b[4]; } h; } u; };
#define h u.h
#define B(i) h.b[i]
int main(void) { return (int)(__builtin_offsetof(struct s, h.a) + __builtin_offsetof(struct s, h.b[1]) + __builtin_offsetof(struct s, B(2))) - 28; }
