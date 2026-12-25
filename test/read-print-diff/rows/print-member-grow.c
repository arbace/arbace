struct s { struct { int h[2]; } u; };
#define h u.h[0]
struct s v;
int main(void) { v.h = 1; return v.h - 1; }
